/*
 * e.c
 *
 *  Created on: Dec 9, 2026
 *      Author: ahaan
 */

/*
 * Board bring-up test: MS5611 (SPI1), KX13x (SPI3), buzzer (TIM2_CH1),
 * WS2812B-2020 (TIM2_CH3 + DMA).   Target: STM32F4, HAL.
 *
 * Fully non-blocking. Nothing in here waits on a flag, a DMA transfer or
 * HAL_Delay(). Each activity is a small state machine:
 *
 *   - Barometer     : reset -> PROM -> (D1, D2 conversions) -> repeat
 *   - Accelerometer : init script -> burst read -> repeat
 *   - Indicator     : LED colours -> buzzer tones -> verdict
 *
 * An SPI transaction is started with HAL_SPI_TransmitReceive_DMA() and the
 * state machine then simply returns. The DMA-complete interrupt raises chip
 * select and flags the result; the next BoardTest_Process() call collects it.
 * Waits (reset time, conversion time, LED/buzzer timing) are deadlines
 * compared against HAL_GetTick(). The three machines run concurrently.
 *
 * Usage:   BoardTest_Start();   once, after the MX_..._Init() calls
 *          BoardTest_Process(); as often as possible (main loop / timer tick)
 */
#include "main.h"
#include "board_test.h"
#include <stdio.h>
#include <string.h>

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi3;
extern TIM_HandleTypeDef htim2;

char tx_buf[128];
/* ===================== USER SETTINGS - CHECK THESE ===================== */
/* Barometer chip select. PA4.                                          */
#define BARO_CS_PORT    GPIOA
#define BARO_CS_PIN     GPIO_PIN_4

/* Accelerometer chip select. PB7.                                        */
#define KX_CS_PORT      GPIOB
#define KX_CS_PIN       GPIO_PIN_7

#define LED_COUNT       1      /* number of chained WS2812B               */
#define LED_LEVEL       32     /* 0..255                                  */
#define BUZZER_HZ       2700   /* set to your buzzer's resonant frequency */
#define SENSOR_PERIOD   200    /* ms between sensor refreshes             */
#define USE_PRINTF      0      /* 1 once printf is retargeted             */
/* ======================================================================= */

#if USE_PRINTF
#define LOG(...) printf(__VA_ARGS__)
#else
#define LOG(...) do { if (0) printf(__VA_ARGS__); } while (0)
#endif

volatile BoardTestResult g_test;

/* True once the deadline t (in HAL ticks) has passed; safe across wrap. */
static uint8_t Due(uint32_t t)
{
    return (int32_t)(HAL_GetTick() - t) >= 0;
}

/* ------------------------------- TIM2 ---------------------------------- */
/* CH1 (buzzer) and CH3 (LED) share one prescaler/period, so they are used
 * one at a time and TIM2 is re-configured for each. The indicator machine
 * guarantees they never overlap.                                          */

static uint32_t Tim2Clock(void)
{
    uint32_t pclk = HAL_RCC_GetPCLK1Freq();
    return ((RCC->CFGR & RCC_CFGR_PPRE1) == 0) ? pclk : 2U * pclk;
}

static void Tim2Config(uint32_t psc, uint32_t arr)
{
    __HAL_TIM_SET_PRESCALER(&htim2, psc);
    __HAL_TIM_SET_AUTORELOAD(&htim2, arr);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    htim2.Instance->EGR = TIM_EGR_UG;          /* load PSC/ARR/CCR now */
}

/* ------------------------------ Buzzer --------------------------------- */
static void Buzzer_On(uint32_t hz)
{
    uint32_t arr = 1000000U / hz - 1U;

    Tim2Config(Tim2Clock() / 1000000U - 1U, arr);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (arr + 1U) / 2U);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
}

static void Buzzer_Off(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
    htim2.Instance->EGR = TIM_EGR_UG;          /* force pin low */
    HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
}

/* ---------------------------- WS2812B-2020 ----------------------------- */
#define WS_RESET_SLOTS  240                    /* 240 x 1.25us = 300us (>280us) */
#define WS_BUF_LEN      (LED_COUNT * 24 + WS_RESET_SLOTS)
#define WS_TIMEOUT      20U                    /* ms */

static uint32_t ws_buf[WS_BUF_LEN];
static volatile uint8_t ws_busy;
static uint32_t ws_t_start;

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3) {
        HAL_TIM_PWM_Stop_DMA(htim, TIM_CHANNEL_3);
        ws_busy = 0;
    }
}

/* Starts a DMA frame setting every LED to one colour and returns at once.
 * ws_busy stays set until the frame (incl. the reset gap) has been sent.   */
static uint8_t WS2812_Start(uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t period = Tim2Clock() / 800000U;   /* 1.25us bit            */
    uint32_t t0h    = period * 24U / 100U;     /* 0.30us (220..380ns)   */
    uint32_t t1h    = period * 70U / 100U;     /* 0.875us (580..1000ns) */
    uint32_t grb    = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
    uint32_t n = 0;

    for (int led = 0; led < LED_COUNT; led++)
        for (int bit = 23; bit >= 0; bit--)
            ws_buf[n++] = (grb & (1UL << bit)) ? t1h : t0h;
    while (n < WS_BUF_LEN)
        ws_buf[n++] = 0;

    Tim2Config(0, period - 1U);
    ws_busy = 1;
    ws_t_start = HAL_GetTick();
    if (HAL_TIM_PWM_Start_DMA(&htim2, TIM_CHANNEL_3, ws_buf, WS_BUF_LEN) != HAL_OK) {
        ws_busy = 0;
        return 0;
    }
    return 1;
}

/* ------------------------------ SPI + DMA ------------------------------ */
#define SPI_MAX_LEN   8U        /* largest transaction incl. the command byte */
#define SPI_TIMEOUT   20U       /* ms; a 7-byte transfer takes ~12 us         */

enum { SPI_IDLE = 0, SPI_BUSY, SPI_DONE, SPI_FAIL };

typedef struct {
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef      *cs_port;
    uint16_t           cs_pin;
    volatile uint8_t   state;
    uint32_t           t_start;
    uint8_t            tx[SPI_MAX_LEN];   /* DMA buffers: static, never on the stack */
    uint8_t            rx[SPI_MAX_LEN];
} SpiDev;

static SpiDev baro_dev;
#ifdef KX_CS_PIN
static SpiDev kx_dev;
#endif

static void Spi_Setup(void)
{
    baro_dev.hspi    = &hspi1;
    baro_dev.cs_port = BARO_CS_PORT;
    baro_dev.cs_pin  = BARO_CS_PIN;
    baro_dev.state   = SPI_IDLE;
    HAL_GPIO_WritePin(baro_dev.cs_port, baro_dev.cs_pin, GPIO_PIN_SET); //De-select the peripheral to begin with
#ifdef KX_CS_PIN
    kx_dev.hspi      = &hspi3;
    kx_dev.cs_port   = KX_CS_PORT;
    kx_dev.cs_pin    = KX_CS_PIN;
    kx_dev.state     = SPI_IDLE;
    HAL_GPIO_WritePin(kx_dev.cs_port, kx_dev.cs_pin, GPIO_PIN_SET); //De-select the peripheral to begin with
#endif
}

static SpiDev *Spi_Find(SPI_HandleTypeDef *h)
{
    if (h == &hspi1) return &baro_dev;
#ifdef KX_CS_PIN
    if (h == &hspi3) return &kx_dev;
#endif
    return NULL;
}

/* Run in the DMA interrupt. HAL calls the first one only after the last
 * clock edge (it waits for BSY to clear), so raising chip select is safe. */
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    SpiDev *d = Spi_Find(hspi);
    if (d) //If it is a valid SPI peripheral
    {
        HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET);
        d->state = SPI_DONE;
    }
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    SpiDev *d = Spi_Find(hspi);
    if (d) {
        HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET);
        d->state = SPI_FAIL;
    }
}

/* Starts sending d->tx[0..len-1] and capturing d->rx[0..len-1], then returns
 * immediately. 1 = DMA running, 0 = could not start. rx[0] is clocked in
 * while the command byte goes out and carries no data.                     */
static uint8_t Spi_Start(SpiDev *d, uint16_t len)
{
    d->state = SPI_BUSY;
    d->t_start = HAL_GetTick();
    HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_RESET);
    HAL_StatusTypeDef s = HAL_SPI_TransmitReceive_DMA(d->hspi, d->tx, d->rx, len);
    if (s != HAL_OK)
    {
        if (s != HAL_BUSY)
        {
        	HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET);
        	d->state = SPI_IDLE;
        }
        return 0;
    }
    return 1;
}

/* Command followed by n response bytes (result in d->rx[1..n]); n = 0 for a
 * command with no response. Padding bytes are zero, which also keeps the
 * KX134 away from MOSI values 0x3C..0x3F.                                  */
static uint8_t Spi_Cmd_Start(SpiDev *d, uint8_t cmd, uint8_t n)
{
    d->tx[0] = cmd;
    for (uint8_t i = 1; i <= n; i++) d->tx[i] = 0;
    return Spi_Start(d, (uint16_t)(1U + n));
}

/* Non-blocking check: SPI_BUSY, SPI_DONE or SPI_FAIL. DONE and FAIL are
 * reported once; the device is then free for the next transaction.         */
static uint8_t Spi_Poll(SpiDev *d)
{
    uint8_t s = d->state;

    if (s == SPI_BUSY)
    {
        if (HAL_GetTick() - d->t_start <= SPI_TIMEOUT)
            return SPI_BUSY;
        HAL_SPI_Abort(d->hspi);                /* DMA interrupt never came */
        HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET);
        s = SPI_FAIL; //Tells us that the SPI transaction failed
    }
    d->state = SPI_IDLE; //Resets SPI status of the corresponding bus
    return s;
}

/* ------------------------------ MS5611 --------------------------------- */
static uint16_t ms_c[8];

static uint8_t MS_Crc4(const uint16_t prom[8])   /* TE app note AN520 */
{
    uint16_t rem = 0;
    for (int i = 0; i < 16; i++) {
        uint16_t w = prom[i >> 1];
        if ((i >> 1) == 7) w &= 0xFF00;
        rem ^= (i & 1) ? (w & 0x00FF) : (w >> 8);
        for (int bit = 0; bit < 8; bit++)
            rem = (rem & 0x8000) ? (uint16_t)((rem << 1) ^ 0x3000) : (uint16_t)(rem << 1);
    }
    return (rem >> 12) & 0x0F;
}

void MS5611_Compensate(const uint16_t c[8], uint32_t d1, uint32_t d2,
                       int32_t *pressure_pa, int32_t *temp_cdeg)
{
    int64_t dT   = (int64_t)d2 - ((int64_t)c[5] << 8);
    int64_t temp = 2000 + dT * c[6] / 8388608;
    int64_t off  = ((int64_t)c[2] << 16) + (int64_t)c[4] * dT / 128;
    int64_t sens = ((int64_t)c[1] << 15) + (int64_t)c[3] * dT / 256;

    if (temp < 2000) {                              /* 2nd order */
        int64_t t2    = dT * dT / 2147483648LL;
        int64_t a     = (temp - 2000) * (temp - 2000);
        int64_t off2  = 5 * a / 2;
        int64_t sens2 = 5 * a / 4;
        if (temp < -1500) {
            int64_t b = (temp + 1500) * (temp + 1500);
            off2  += 7 * b;
            sens2 += 11 * b / 2;
        }
        temp -= t2;
        off  -= off2;
        sens -= sens2;
    }
    *temp_cdeg   = (int32_t)temp;
    *pressure_pa = (int32_t)(((int64_t)d1 * sens / 2097152 - off) / 32768);
}

static uint8_t Baro_Plausible(void)
{
    return g_test.pressure_pa > 30000 && g_test.pressure_pa < 110000 &&
           g_test.temp_cdeg > -2000  && g_test.temp_cdeg < 8500;
}

enum {
    B_RST_TX, B_RST_XFER, B_RST_GAP,        /* reset, then wait for PROM load  */
    B_PROM_TX, B_PROM_XFER,                 /* 8 x PROM word                   */
    B_CONV_TX, B_CONV_XFER, B_CONV_GAP,     /* start D1 / D2, wait conversion  */
    B_ADC_TX, B_ADC_XFER,                   /* read 24-bit result              */
    B_CYCLE_GAP, B_FAIL
};

static struct {
    uint8_t  st, idx, which;                /* which: 0 = D1 (pressure), 1 = D2 */
    uint32_t t, d[2];
} b;
static volatile uint8_t baro_done;

static void Baro_Fail(void)
{
    b.st = B_FAIL;
    g_test.baro_ok = 0;
    baro_done = 1;
}

static void Baro_Process(void)
{
    uint8_t r;

    switch (b.st) {
    case B_RST_TX:
        if (!Spi_Cmd_Start(&baro_dev, 0x1E, 0)) { Baro_Fail(); break; } //If not able to send the command, fail it.
        b.st = B_RST_XFER;												//Else go into transfer intermediate state.
        break;

    case B_RST_XFER:
        r = Spi_Poll(&baro_dev); //Check whether process is done or no
        if (r == SPI_BUSY) break; //Timeout not happened yet, stuff is still going on.
        if (r != SPI_DONE) //Unsuccessful Transmit Receive sequence
        {
        	Baro_Fail();
        	break;
        }
        //Successful Transmit Receive sequence
        b.t  = HAL_GetTick() + 5;           /* PROM reload: 2.8 ms min */
        b.st = B_RST_GAP;
        break;

    case B_RST_GAP:
        if (!Due(b.t))
        	break;
        b.idx = 0;
        b.st  = B_PROM_TX;
        break;

    case B_PROM_TX:
        if (!Spi_Cmd_Start(&baro_dev, (uint8_t)(0xA0 + 2 * b.idx), 2)) { Baro_Fail(); break; }
        b.st = B_PROM_XFER;
        break;

    case B_PROM_XFER: //Configures the MS5611, and gets the nice config params
        r = Spi_Poll(&baro_dev);
        if (r == SPI_BUSY) break;
        if (r != SPI_DONE)
        {
        	Baro_Fail();
        	break;
        }
        ms_c[b.idx] = (uint16_t)((baro_dev.rx[1] << 8) | baro_dev.rx[2]);
        LOG("PROM[%d] = %u\r\n", b.idx, ms_c[b.idx]);
        if (++b.idx < 8) { b.st = B_PROM_TX; break; }
        /* all-zero data passes the CRC, so reject stuck lines explicitly */
        if (ms_c[1] == 0 || ms_c[1] == 0xFFFF ||
            MS_Crc4(ms_c) != (ms_c[7] & 0x0F)) { Baro_Fail(); break; }
        b.which = 0;
        b.st    = B_CONV_TX;
        break;

    case B_CONV_TX:                         /* OSR 4096: D1 = 0x48, D2 = 0x58 */
        if (!Spi_Cmd_Start(&baro_dev, b.which ? 0x58 : 0x48, 0)) //Decides which Barometer data to load in. If it ain't work, fail it.
        {
        	Baro_Fail();
        	break;
        }
        b.st = B_CONV_XFER;
        break;

    case B_CONV_XFER:
        r = Spi_Poll(&baro_dev);
        if (r == SPI_BUSY) break;
        if (r != SPI_DONE) { Baro_Fail(); break; }
        b.t  = HAL_GetTick() + 11;          /* OSR4096: 9.04 ms max */
        b.st = B_CONV_GAP;
        break;

    case B_CONV_GAP: //It's just a fancy (but non-blocking) delay bro
        if (Due(b.t))
        	b.st = B_ADC_TX;
        break;

    case B_ADC_TX:
        if (!Spi_Cmd_Start(&baro_dev, 0x00, 3))
        {
        	Baro_Fail();
        	break;
        }
        b.st = B_ADC_XFER;
        break;

    case B_ADC_XFER: {
        uint32_t v;
        r = Spi_Poll(&baro_dev);
        if (r == SPI_BUSY) break;
        if (r != SPI_DONE) { Baro_Fail(); break; }
        v = ((uint32_t)baro_dev.rx[1] << 16) | ((uint32_t)baro_dev.rx[2] << 8) | baro_dev.rx[3];
        if (v == 0 || v == 0xFFFFFF) { Baro_Fail(); break; }
        b.d[b.which] = v;
        if (b.which == 0) {                 /* now the temperature conversion */
            b.which = 1;
            b.st    = B_CONV_TX;
            break;
        }
        {
            int32_t p, t;
            MS5611_Compensate(ms_c, b.d[0], b.d[1], &p, &t);
            g_test.pressure_pa = p;
            g_test.temp_cdeg   = t;
        }
        g_test.baro_ok = Baro_Plausible();
        baro_done = 1;
        LOG("MS5611: %s  P=%ld Pa  T=%ld (0.01C)\r\n", g_test.baro_ok ? "PASS" : "FAIL",
            (long)g_test.pressure_pa, (long)g_test.temp_cdeg);
        b.t  = HAL_GetTick() + SENSOR_PERIOD;
        b.st = B_CYCLE_GAP;
        break;
    }

    case B_CYCLE_GAP:
        if (!Due(b.t)) break;
        b.which = 0;
        b.st    = B_CONV_TX;
        break;

    default:                                /* B_FAIL: stay put */
        break;
    }
}

/* --------------------------- KX132 / KX134 ----------------------------- */
static volatile uint8_t kx_done;   /* 1 once the first result (or a failure) is in */

#ifdef KX_CS_PIN
#define KX_WHO_AM_I   0x13
#define KX_COTR       0x12
#define KX_XOUT_L     0x08
#define KX_CNTL1      0x1B
#define KX_CNTL2      0x1C
#define KX_ODCNTL     0x21

enum { OP_WR, OP_RD_ID, OP_RD_COTR };
typedef struct { uint8_t op, reg, val; uint16_t wait_ms; } KxStep;

/* Init script. wait_ms is the pause after the step completes. */
static const KxStep kx_init[] = { //All the needed instructions
    { OP_WR,      0x7F,        0x00, 0  },  /* Kionix TN027 software reset  */
    { OP_WR,      KX_CNTL2,    0x00, 0  },
    { OP_WR,      KX_CNTL2,    0x80, 5  },
    { OP_RD_ID,   KX_WHO_AM_I, 0,    0  },  /* 0x46 = KX134, 0x3D = KX132   */
    { OP_RD_COTR, KX_COTR,     0,    0  },  /* must read 0x55               */
    { OP_WR,      KX_CNTL1,    0x00, 0  },  /* standby                      */
    { OP_WR,      KX_ODCNTL,   0x06, 0  },  /* 50 Hz                        */
    { OP_WR,      KX_CNTL1,    0xC0, 50 },  /* operate, hi-res; 1st sample  */
};
#define KX_INIT_LEN  (sizeof kx_init / sizeof kx_init[0])

enum {
    K_PWR_WAIT, K_STEP_TX, K_STEP_XFER, K_GAP,
    K_RUN_TX, K_RUN_XFER, K_RUN_GAP, K_FAIL
};

static struct { uint8_t st, i; uint32_t t; int32_t lsb_per_g; } k;

static void Kx_Fail(void)
{
    k.st = K_FAIL;
    g_test.kx_ok = 0;
    kx_done = 1;
}

/* Board must be still: total acceleration should be about 1 g (+/-20%). */
static uint8_t Accel_Plausible(void)
{
    int64_t x = g_test.ax_mg, y = g_test.ay_mg, z = g_test.az_mg;
    int64_t m2 = x * x + y * y + z * z;
    return m2 > 800LL * 800LL && m2 < 1200LL * 1200LL;
}

static void Kx_Process(void)
{
    uint8_t r, ok;
    const KxStep *s;

    switch (k.st) {
    case K_PWR_WAIT:                        /* 50 ms max power-up time */
        if (!Due(k.t)) break;
        k.i  = 0; //Loads the reset operation in as the next operation to perform.
        k.st = K_STEP_TX;
        break;

    case K_STEP_TX:
        s = &kx_init[k.i];
        if (s->op == OP_WR)
        {
            kx_dev.tx[0] = (uint8_t)(s->reg & 0x7F); //Makes MSB 0, for writing to the reg.
            kx_dev.tx[1] = s->val;
            ok = Spi_Start(&kx_dev, 2); //Sends the
        }
        else
        {
            ok = Spi_Cmd_Start(&kx_dev, (uint8_t)(s->reg | 0x80), 1); //Makes MSB 1, for reading to the reg.
        }
        if (!ok) { Kx_Fail(); break; } // it failed buddy
        k.st = K_STEP_XFER; //didn't fail, go to next
        break;

    case K_STEP_XFER:
        r = Spi_Poll(&kx_dev);
        if (r == SPI_BUSY) break; //its busy
        if (r != SPI_DONE) { Kx_Fail(); break; } //timed out or failed
        s = &kx_init[k.i];
        if (s->op == OP_RD_ID) {
            uint8_t id = kx_dev.rx[1];
            g_test.kx_whoami = id;
            if      (id == 0x46) k.lsb_per_g = 4096;     /* KX134, +/-8g */
            else if (id == 0x3D) k.lsb_per_g = 16384;    /* KX132, +/-2g */
            else { Kx_Fail(); break; }
        } else if (s->op == OP_RD_COTR && kx_dev.rx[1] != 0x55) { // Checks the command test response
            Kx_Fail();
            break;
        }
        k.t = HAL_GetTick() + s->wait_ms;
        k.i++; //next init command
        k.st = K_GAP;
        break;

    case K_GAP:
        if (!Due(k.t)) break;
        k.st = (k.i < KX_INIT_LEN) ? K_STEP_TX : K_RUN_TX; //If initialization commands are still left, execute them. Else go to the normal.
        break;

    case K_RUN_TX:
        if (!Spi_Cmd_Start(&kx_dev, (uint8_t)(KX_XOUT_L | 0x80), 6)) { Kx_Fail(); break; }
        k.st = K_RUN_XFER;
        break;

    case K_RUN_XFER: {
        const uint8_t *d = &kx_dev.rx[1];
        r = Spi_Poll(&kx_dev);
        if (r == SPI_BUSY) break;
        if (r != SPI_DONE) { Kx_Fail(); break; }
        g_test.ax_mg = (int16_t)(d[0] | (d[1] << 8)) * 1000 / k.lsb_per_g;
        g_test.ay_mg = (int16_t)(d[2] | (d[3] << 8)) * 1000 / k.lsb_per_g;
        g_test.az_mg = (int16_t)(d[4] | (d[5] << 8)) * 1000 / k.lsb_per_g;
        g_test.kx_ok = Accel_Plausible();
        kx_done = 1;
        LOG("KX: %s  ID=0x%02X  %ld %ld %ld mg\r\n", g_test.kx_ok ? "PASS" : "FAIL",
            g_test.kx_whoami, (long)g_test.ax_mg, (long)g_test.ay_mg, (long)g_test.az_mg);
        k.t  = HAL_GetTick() + SENSOR_PERIOD;
        k.st = K_RUN_GAP;
        break;
    }

    case K_RUN_GAP:
        if (Due(k.t)) k.st = K_RUN_TX;
        break;

    default:                                /* K_FAIL: stay put */
        break;
    }
}
#endif /* KX_CS_PIN */

/* ------------------------------ Indicator ------------------------------ */
/* LED colours, buzzer tones and the final verdict, one step per call. Each
 * step starts something and sets a deadline; it never waits.              */
static struct { uint8_t step, beeps, pass, led_ok; uint32_t t; } ind;

#define IND_NEXT(ms)  do { ind.t = HAL_GetTick() + (ms); ind.step++; } while (0)
#define LED(r, g, bl) do { if (!WS2812_Start((r), (g), (bl))) ind.led_ok = 0; } while (0)

static void Indicator_Process(void)
{
    if (ws_busy) {                          /* LED frame still going out */
        if (HAL_GetTick() - ws_t_start > WS_TIMEOUT) {
            HAL_TIM_PWM_Stop_DMA(&htim2, TIM_CHANNEL_3);
            ws_busy = 0;
            ind.led_ok = 0;
        }
        return;
    }
    if (!Due(ind.t)) return;

    switch (ind.step) {
    /* LED: red, green, blue, white, off (check by eye) */
    case 0:  LED(LED_LEVEL, 0, 0);                  IND_NEXT(700); break;
    case 1:  LED(0, LED_LEVEL, 0);                  IND_NEXT(700); break;
    case 2:  LED(0, 0, LED_LEVEL);                  IND_NEXT(700); break;
    case 3:  LED(LED_LEVEL, LED_LEVEL, LED_LEVEL);  IND_NEXT(700); break;
    case 4:  LED(0, 0, 0);                          IND_NEXT(0);   break;
    /* Buzzer: three rising tones (check by ear) */
    case 5:  Buzzer_On(BUZZER_HZ / 2);              IND_NEXT(200); break;
    case 6:  Buzzer_Off();                          IND_NEXT(100); break;
    case 7:  Buzzer_On(BUZZER_HZ * 3 / 4);          IND_NEXT(200); break;
    case 8:  Buzzer_Off();                          IND_NEXT(100); break;
    case 9:  Buzzer_On(BUZZER_HZ);                  IND_NEXT(400); break;
    case 10: Buzzer_Off();                          IND_NEXT(500); break;
    /* Verdict: wait (without blocking) until both sensors have reported.
     * green + 1 beep = both pass; red + 3 beeps = at least one failed.   */
    case 11:
        if (!(baro_done && kx_done)) return;
        ind.pass  = g_test.baro_ok && g_test.kx_ok;
        ind.beeps = ind.pass ? 1 : 3;
        ind.step  = 12;
        break;
    case 12: Buzzer_On(BUZZER_HZ);                  IND_NEXT(ind.pass ? 300 : 100); break;
    case 13:
        Buzzer_Off();
        ind.beeps--;
        ind.t    = HAL_GetTick() + (ind.beeps ? 100 : 0);
        ind.step = ind.beeps ? 12 : 14;
        break;
    case 14:
        if (g_test.baro_ok && g_test.kx_ok)
        	LED(LED_LEVEL, LED_LEVEL, LED_LEVEL);
        else if (g_test.baro_ok && !g_test.kx_ok)
        	LED(0, 0, LED_LEVEL);
        else if (g_test.kx_ok && !g_test.baro_ok)
        	LED(0, LED_LEVEL, 0);
        else
        	LED(LED_LEVEL, 0, 0);
        IND_NEXT(0);
        break;
    case 15:
        LOG("LED DMA: %s\r\n", ind.led_ok ? "OK" : "FAIL");
        g_test.done = 1;
        ind.step = 16;
        break;
    default:
        break;
    }
}

/* ------------------------------ Public API ----------------------------- */
void BoardTest_Start(void)
{
    uint32_t now = HAL_GetTick();

    memset((void *)&g_test, 0, sizeof g_test);
    Spi_Setup();                            /* also deselects both sensors */

    memset(&ind, 0, sizeof ind);
    ind.led_ok = 1;
    ind.t = now;

    memset(&b, 0, sizeof b);
    b.st = B_RST_TX;
    baro_done = 0;

#ifdef KX_CS_PIN
    memset(&k, 0, sizeof k);
    k.st = K_PWR_WAIT;
    k.t  = now + 50;
    kx_done = 0;
#else
    LOG("KX: SKIPPED (chip select not set)\r\n");
    kx_done = 1;                            /* verdict will read as a failure */
#endif
}

/* Never blocks; call it as often as you like. */
void BoardTest_Process(void)
{
    Indicator_Process();
    Baro_Process();
#ifdef KX_CS_PIN
    Kx_Process();
#endif
    int len = snprintf(tx_buf, sizeof(tx_buf), "%ld %ld %ld\r\n", g_test.ax_mg, g_test.ay_mg, g_test.az_mg);

    if(len > 0)
    {
    	CDC_Transmit_FS((uint8_t *)tx_buf, len);
    }

}

#ifndef BOARD_TEST_H
#define BOARD_TEST_H

#include <stdint.h>

typedef struct {
    uint8_t  done;            /* 1 once the LED/buzzer sequence and verdict are finished */

    uint8_t  baro_ok;
    int32_t  pressure_pa;     /* Pa (= 0.01 mbar)  */
    int32_t  temp_cdeg;       /* 0.01 degC         */

    uint8_t  kx_ok;
    uint8_t  kx_whoami;       /* 0x46 = KX134, 0x3D = KX132 */
    int32_t  ax_mg, ay_mg, az_mg;
} BoardTestResult;

/* Watch this in the debugger (Live Expressions) */
extern volatile BoardTestResult g_test;
extern char tx_buf[128];

void BoardTest_Start(void);     /* once, after peripheral init            */
void BoardTest_Process(void);   /* non-blocking; call repeatedly           */

/* MS5611 maths, exposed so it can be checked against the datasheet example */
void MS5611_Compensate(const uint16_t c[8], uint32_t d1, uint32_t d2,
                       int32_t *pressure_pa, int32_t *temp_cdeg);

#endif

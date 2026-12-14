/* USER CODE BEGIN Header */

/**

  ******************************************************************************

  * @file           : main.c

  * @brief          : Main program body

  ******************************************************************************

  * @attention

  *

  * Copyright (c) 2026 STMicroelectronics.

  * All rights reserved.

  *

  * This software is licensed under terms that can be found in the LICENSE file

  * in the root directory of this software component.

  * If no LICENSE file comes with this software, it is provided AS-IS.

  *

  ******************************************************************************

  */

/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/

#include "main.h"

#include "usb_device.h"
#include "usbd_cdc_if.h"

#include <stdio.h>
#include <string.h>



/* Private includes ----------------------------------------------------------*/

/* USER CODE BEGIN Includes */

#include "board_test.h"

#include "flash.h"

/* USER CODE END Includes */



/* Private typedef -----------------------------------------------------------*/

/* USER CODE BEGIN PTD */



/* USER CODE END PTD */



/* Private define ------------------------------------------------------------*/

/* USER CODE BEGIN PD */



/* USER CODE END PD */



/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PM */



/* USER CODE END PM */



/* Private variables ---------------------------------------------------------*/

ADC_HandleTypeDef hadc1;

DMA_HandleTypeDef hdma_adc1;



CAN_HandleTypeDef hcan1;

CAN_HandleTypeDef hcan2;



QSPI_HandleTypeDef hqspi;

DMA_HandleTypeDef hdma_quadspi;



SPI_HandleTypeDef hspi1;

SPI_HandleTypeDef hspi3;

DMA_HandleTypeDef hdma_spi1_rx;

DMA_HandleTypeDef hdma_spi1_tx;

DMA_HandleTypeDef hdma_spi3_rx;

DMA_HandleTypeDef hdma_spi3_tx;



TIM_HandleTypeDef htim2;

DMA_HandleTypeDef hdma_tim2_up_ch3;



/* USER CODE BEGIN PV */

	uint16_t adc_values[6]; //Storing the adc values. First three to prevent overwrites. Last three to read.

/* USER CODE END PV */



/* Private function prototypes -----------------------------------------------*/

void SystemClock_Config(void);

static void MX_GPIO_Init(void);

static void MX_DMA_Init(void);

static void MX_CAN1_Init(void);

static void MX_CAN2_Init(void);

static void MX_QUADSPI_Init(void);

static void MX_SPI1_Init(void);

static void MX_SPI3_Init(void);

static void MX_TIM2_Init(void);

static void MX_ADC1_Init(void);

/* USER CODE BEGIN PFP */



/* USER CODE END PFP */



/* Private user code ---------------------------------------------------------*/

/* USER CODE BEGIN 0 */



/* USER CODE END 0 */



/**

  * @brief  The application entry point.

  * @retval int

  */

int main(void)
{
    /* Reset peripherals, initialize Flash interface and SysTick. */
    HAL_Init();

    /* Configure the system clock. */
    SystemClock_Config();

    /* Initialize all configured peripherals. */
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_CAN1_Init();
    MX_CAN2_Init();
    MX_QUADSPI_Init();
    MX_SPI1_Init();
    MX_SPI3_Init();
    MX_TIM2_Init();
    MX_ADC1_Init();
    MX_USB_DEVICE_Init();

    /* USER CODE BEGIN 2 */

    /*
     * Read the external flash JEDEC ID.
     * W25Q128JV should return: EF 40 18.
     */
    uint8_t flash_id[3] = {0};
    QSPI_CommandTypeDef qspi_cmd = {0};
    HAL_StatusTypeDef qspi_status;
    char usb_message[64];

    qspi_cmd.Instruction = 0x9F;  /* Read JEDEC ID */
    qspi_cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    qspi_cmd.AddressMode = QSPI_ADDRESS_NONE;
    qspi_cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    qspi_cmd.DataMode = QSPI_DATA_1_LINE;
    qspi_cmd.DummyCycles = 0;
    qspi_cmd.NbData = 3;
    qspi_cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
    qspi_cmd.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    qspi_cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    qspi_status = HAL_QSPI_Command(&hqspi, &qspi_cmd, 1000);

    if (qspi_status == HAL_OK)
    {
        qspi_status = HAL_QSPI_Receive(&hqspi, flash_id, 1000);
    }

    if (qspi_status == HAL_OK)
    {
        snprintf(usb_message, sizeof(usb_message),
                 "Flash ID: %02X %02X %02X\r\n",
                 flash_id[0], flash_id[1], flash_id[2]);
    }
    else
    {
        snprintf(usb_message, sizeof(usb_message),
                 "QSPI ERROR: HAL status %d\r\n", (int)qspi_status);
    }

    /* Start the existing board tests and ADC DMA. */
    BoardTest_Start();
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_values, 6);

    /* USER CODE END 2 */

    /* Infinite loop. */
    while (1)
    {
        BoardTest_Process();

        /*
         * Retry USB CDC transmission once per second.
         * If USB is not configured yet, a later attempt will retry.
         */
        static uint32_t last_usb_transmit = 0;

        if ((HAL_GetTick() - last_usb_transmit) >= 1000U)
        {
            last_usb_transmit = HAL_GetTick();

            (void)CDC_Transmit_FS((uint8_t *)usb_message,
                                  (uint16_t)strlen(usb_message));
        }
    }
}

/**

  * @brief System Clock Configuration

  * @retval None

  */

void SystemClock_Config(void)

{

  RCC_OscInitTypeDef RCC_OscInitStruct = {0};

  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};



  /** Configure the main internal regulator output voltage

  */

  __HAL_RCC_PWR_CLK_ENABLE();

  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);



  /** Initializes the RCC Oscillators according to the specified parameters

  * in the RCC_OscInitTypeDef structure.

  */

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;

  RCC_OscInitStruct.HSEState = RCC_HSE_ON;

  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;

  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;

  RCC_OscInitStruct.PLL.PLLM = 8;

  RCC_OscInitStruct.PLL.PLLN = 240;

  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV6;

  RCC_OscInitStruct.PLL.PLLQ = 5;

  RCC_OscInitStruct.PLL.PLLR = 2;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)

  {

    Error_Handler();

  }



  /** Initializes the CPU, AHB and APB buses clocks

  */

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK

                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;

  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;

  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;

  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;



  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)

  {

    Error_Handler();

  }

}



/**

  * @brief ADC1 Initialization Function

  * @param None

  * @retval None

  */

static void MX_ADC1_Init(void)

{



  /* USER CODE BEGIN ADC1_Init 0 */



  /* USER CODE END ADC1_Init 0 */



  ADC_ChannelConfTypeDef sConfig = {0};



  /* USER CODE BEGIN ADC1_Init 1 */



  /* USER CODE END ADC1_Init 1 */



  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)

  */

  hadc1.Instance = ADC1;

  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;

  hadc1.Init.Resolution = ADC_RESOLUTION_12B;

  hadc1.Init.ScanConvMode = ENABLE;

  hadc1.Init.ContinuousConvMode = ENABLE;

  hadc1.Init.DiscontinuousConvMode = DISABLE;

  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;

  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;

  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;

  hadc1.Init.NbrOfConversion = 3;

  hadc1.Init.DMAContinuousRequests = ENABLE;

  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;

  if (HAL_ADC_Init(&hadc1) != HAL_OK)

  {

    Error_Handler();

  }



  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.

  */

  sConfig.Channel = ADC_CHANNEL_14;

  sConfig.Rank = 1;

  sConfig.SamplingTime = ADC_SAMPLETIME_84CYCLES;

  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)

  {

    Error_Handler();

  }



  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.

  */

  sConfig.Channel = ADC_CHANNEL_11;

  sConfig.Rank = 2;

  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)

  {

    Error_Handler();

  }



  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.

  */

  sConfig.Channel = ADC_CHANNEL_8;

  sConfig.Rank = 3;

  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN ADC1_Init 2 */



  /* USER CODE END ADC1_Init 2 */



}



/**

  * @brief CAN1 Initialization Function

  * @param None

  * @retval None

  */

static void MX_CAN1_Init(void)

{



  /* USER CODE BEGIN CAN1_Init 0 */



  /* USER CODE END CAN1_Init 0 */



  /* USER CODE BEGIN CAN1_Init 1 */



  /* USER CODE END CAN1_Init 1 */

  hcan1.Instance = CAN1;

  hcan1.Init.Prescaler = 16;

  hcan1.Init.Mode = CAN_MODE_NORMAL;

  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;

  hcan1.Init.TimeSeg1 = CAN_BS1_1TQ;

  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;

  hcan1.Init.TimeTriggeredMode = DISABLE;

  hcan1.Init.AutoBusOff = DISABLE;

  hcan1.Init.AutoWakeUp = DISABLE;

  hcan1.Init.AutoRetransmission = DISABLE;

  hcan1.Init.ReceiveFifoLocked = DISABLE;

  hcan1.Init.TransmitFifoPriority = DISABLE;

  if (HAL_CAN_Init(&hcan1) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN CAN1_Init 2 */



  /* USER CODE END CAN1_Init 2 */



}



/**

  * @brief CAN2 Initialization Function

  * @param None

  * @retval None

  */

static void MX_CAN2_Init(void)

{



  /* USER CODE BEGIN CAN2_Init 0 */



  /* USER CODE END CAN2_Init 0 */



  /* USER CODE BEGIN CAN2_Init 1 */



  /* USER CODE END CAN2_Init 1 */

  hcan2.Instance = CAN2;

  hcan2.Init.Prescaler = 16;

  hcan2.Init.Mode = CAN_MODE_NORMAL;

  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;

  hcan2.Init.TimeSeg1 = CAN_BS1_1TQ;

  hcan2.Init.TimeSeg2 = CAN_BS2_1TQ;

  hcan2.Init.TimeTriggeredMode = DISABLE;

  hcan2.Init.AutoBusOff = DISABLE;

  hcan2.Init.AutoWakeUp = DISABLE;

  hcan2.Init.AutoRetransmission = DISABLE;

  hcan2.Init.ReceiveFifoLocked = DISABLE;

  hcan2.Init.TransmitFifoPriority = DISABLE;

  if (HAL_CAN_Init(&hcan2) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN CAN2_Init 2 */



  /* USER CODE END CAN2_Init 2 */



}



/**

  * @brief QUADSPI Initialization Function

  * @param None

  * @retval None

  */

static void MX_QUADSPI_Init(void)

{



  /* USER CODE BEGIN QUADSPI_Init 0 */



  /* USER CODE END QUADSPI_Init 0 */



  /* USER CODE BEGIN QUADSPI_Init 1 */



  /* USER CODE END QUADSPI_Init 1 */

  /* QUADSPI parameter configuration*/

  hqspi.Instance = QUADSPI;

  hqspi.Init.ClockPrescaler = 255;

  hqspi.Init.FifoThreshold = 1;

  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;

  hqspi.Init.FlashSize = 23;

  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_1_CYCLE;

  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;

  hqspi.Init.FlashID = QSPI_FLASH_ID_1;

  hqspi.Init.DualFlash = QSPI_DUALFLASH_DISABLE;

  if (HAL_QSPI_Init(&hqspi) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN QUADSPI_Init 2 */



  /* USER CODE END QUADSPI_Init 2 */



}



/**

  * @brief SPI1 Initialization Function

  * @param None

  * @retval None

  */

static void MX_SPI1_Init(void)

{



  /* USER CODE BEGIN SPI1_Init 0 */



  /* USER CODE END SPI1_Init 0 */



  /* USER CODE BEGIN SPI1_Init 1 */



  /* USER CODE END SPI1_Init 1 */

  /* SPI1 parameter configuration*/

  hspi1.Instance = SPI1;

  hspi1.Init.Mode = SPI_MODE_MASTER;

  hspi1.Init.Direction = SPI_DIRECTION_2LINES;

  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;

  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;

  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;

  hspi1.Init.NSS = SPI_NSS_SOFT;

  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;

  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;

  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;

  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;

  hspi1.Init.CRCPolynomial = 10;

  if (HAL_SPI_Init(&hspi1) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN SPI1_Init 2 */



  /* USER CODE END SPI1_Init 2 */



}



/**

  * @brief SPI3 Initialization Function

  * @param None

  * @retval None

  */

static void MX_SPI3_Init(void)

{



  /* USER CODE BEGIN SPI3_Init 0 */



  /* USER CODE END SPI3_Init 0 */



  /* USER CODE BEGIN SPI3_Init 1 */



  /* USER CODE END SPI3_Init 1 */

  /* SPI3 parameter configuration*/

  hspi3.Instance = SPI3;

  hspi3.Init.Mode = SPI_MODE_MASTER;

  hspi3.Init.Direction = SPI_DIRECTION_2LINES;

  hspi3.Init.DataSize = SPI_DATASIZE_8BIT;

  hspi3.Init.CLKPolarity = SPI_POLARITY_LOW;

  hspi3.Init.CLKPhase = SPI_PHASE_1EDGE;

  hspi3.Init.NSS = SPI_NSS_SOFT;

  hspi3.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;

  hspi3.Init.FirstBit = SPI_FIRSTBIT_MSB;

  hspi3.Init.TIMode = SPI_TIMODE_DISABLE;

  hspi3.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;

  hspi3.Init.CRCPolynomial = 10;

  if (HAL_SPI_Init(&hspi3) != HAL_OK)

  {

    Error_Handler();

  }

  /* USER CODE BEGIN SPI3_Init 2 */



  /* USER CODE END SPI3_Init 2 */



}



/**

  * @brief TIM2 Initialization Function

  * @param None

  * @retval None

  */

static void MX_TIM2_Init(void)

{



  /* USER CODE BEGIN TIM2_Init 0 */



  /* USER CODE END TIM2_Init 0 */



  TIM_ClockConfigTypeDef sClockSourceConfig = {0};

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  TIM_OC_InitTypeDef sConfigOC = {0};



  /* USER CODE BEGIN TIM2_Init 1 */



  /* USER CODE END TIM2_Init 1 */

  htim2.Instance = TIM2;

  htim2.Init.Prescaler = 0;

  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;

  htim2.Init.Period = 4294967295;

  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;

  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)

  {

    Error_Handler();

  }

  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;

  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)

  {

    Error_Handler();

  }

  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)

  {

    Error_Handler();

  }

  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;

  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;

  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)

  {

    Error_Handler();

  }

  sConfigOC.OCMode = TIM_OCMODE_PWM1;

  sConfigOC.Pulse = 10;

  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;

  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)

  {

    Error_Handler();

  }

  __HAL_TIM_DISABLE_OCxPRELOAD(&htim2, TIM_CHANNEL_1);

  sConfigOC.Pulse = 0;

  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)

  {

    Error_Handler();
  }

  __HAL_TIM_DISABLE_OCxPRELOAD(&htim2, TIM_CHANNEL_1);
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

  HAL_TIM_MspPostInit(&htim2);
}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{
  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* DMA interrupt init */
  HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);

  HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);

  HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

  HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);

  HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

  HAL_NVIC_SetPriority(DMA2_Stream3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream3_IRQn);

  HAL_NVIC_SetPriority(DMA2_Stream7_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream7_IRQn);
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8 | GPIO_PIN_9, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);

  /* Configure GPIO pins : PA4 PA8 PA9 */
  GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_8 | GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Configure GPIO pin : PB7 */
  GPIO_InitStruct.Pin = GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_QSPI_RxCpltCallback(QSPI_HandleTypeDef *hqspi)
{
  /* The flash handle may not be initialized when this callback runs. */
  if ((flashy == NULL) || (flashy->hqspi != hqspi))
  {
    return;
  }

  if (!flashy->checked_wel)
  {
    flashy->checked_wel = 1;
    flashy->wel = (flashy->status & 2);
  }
  else
  {
    flashy->read_done = 1;
  }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc->Instance == ADC1)
  {
    /* Existing ADC callback intentionally left unchanged. */
  }
}

/* USER CODE END 4 */

/**
  * @brief Period elapsed callback in non blocking mode
  * @note This function is called when TIM1 interrupt takes place.
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM1)
  {
    HAL_IncTick();
  }
}

/**
  * @brief This function is executed in case of error occurrence.
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
/**
  * @brief Reports the name of the source file and the source line number
  * where the assert_param error has occurred.
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User may add implementation to report file and line here. */
}
#endif /* USE_FULL_ASSERT */

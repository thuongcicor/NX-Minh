/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "../../Drivers/MLX90393_Lib/mlx90393.h"
#include <stdio.h>
#include <string.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define 	ON              GPIO_PIN_SET
#define 	OFF        	    GPIO_PIN_RESET

#define 	SizeOfBuff		9
#define 	debounceDelay 	20

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;

/* USER CODE BEGIN PV */

mlx90393_t sensor;
float x = 0;
float y = 0;
float z = 0;
float t = 0;

uint8_t RX_Data[SizeOfBuff] = {0};
uint8_t TX_Data[SizeOfBuff] = {0};
uint8_t isReceived = 0x00;
uint8_t outputState = 0;
uint8_t numberRL = 0;

uint8_t lenOftempChar = 0;
char tempChar[50] = {0};

uint8_t check_PCBA;
uint8_t state_PCBA;
uint8_t old_PCBA;
uint32_t debounceTime = 20;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Init_All_Channel(void) {
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, LED_USER_Pin|OUT_SPI_nCS_SCK_Pin|OUT_SPI_MOSI_MISO_Pin|OUT_SPI_DRY_TRG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(OUT_CURRENT_PCBA_GPIO_Port, OUT_CURRENT_PCBA_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_PSU_PCBA_Pin|OUT_DMM_VDD_Pin|OUT_DMM_PS_ON_Pin, GPIO_PIN_RESET);
}
//--------RelayOut------------------------------------------
uint8_t RelayOut(uint8_t channel, uint8_t state) {
	//------Process data Received------------------------------
	switch (numberRL) {
		case 1: HAL_GPIO_WritePin(OUT_PSU_PCBA_GPIO_Port, OUT_PSU_PCBA_Pin, outputState);
		    	break;
		case 2: HAL_GPIO_WritePin(OUT_DMM_VDD_GPIO_Port, OUT_DMM_VDD_Pin, outputState);
		        break;
		case 4: HAL_GPIO_WritePin(OUT_CURRENT_PCBA_GPIO_Port, OUT_CURRENT_PCBA_Pin, outputState);
		        break;
		case 5: HAL_GPIO_WritePin(OUT_DMM_PS_ON_GPIO_Port, OUT_DMM_PS_ON_Pin, outputState);
		        break;
		case 6: HAL_GPIO_WritePin(OUT_SPI_DRY_TRG_GPIO_Port, OUT_SPI_DRY_TRG_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_nCS_SCK_GPIO_Port, OUT_SPI_nCS_SCK_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_MOSI_MISO_GPIO_Port, OUT_SPI_MOSI_MISO_Pin, outputState);
		        break;
		case 7: HAL_GPIO_WritePin(OUT_SPI_DRY_TRG_GPIO_Port, OUT_SPI_DRY_TRG_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_nCS_SCK_GPIO_Port, OUT_SPI_nCS_SCK_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_MOSI_MISO_GPIO_Port, OUT_SPI_MOSI_MISO_Pin, outputState);
		        break;
		case 8: HAL_GPIO_WritePin(OUT_SPI_DRY_TRG_GPIO_Port, OUT_SPI_DRY_TRG_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_nCS_SCK_GPIO_Port, OUT_SPI_nCS_SCK_Pin, outputState);
		        HAL_GPIO_WritePin(OUT_SPI_MOSI_MISO_GPIO_Port, OUT_SPI_MOSI_MISO_Pin, outputState);
		        break;
		default: return HAL_ERROR;
              	 break;
    }
    return HAL_OK;
}
//--------MLX90393 Sensor Init------------------------------------------
uint8_t MLX90393_SensorInit(void) {
	if (!mlx90393_init(&sensor, &hspi1, MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin)) {
		return HAL_ERROR;
	}

	return HAL_OK;
}
//--------MLX90393 Sensor Read------------------------------------------
uint8_t MLX90393_SensorRead(float *rx, float *ry, float *rz, float *rt) {
	if (!mlx90393_readData(&sensor)) {
		return HAL_ERROR;
	}
	*rx = sensor._data.x;
	*ry = sensor._data.y;
	*rz = sensor._data.z;
	*rt = sensor._data.t;

	return HAL_OK;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  check_PCBA = HAL_GPIO_ReadPin(MCU_CLOSE_PCBA_GPIO_Port, MCU_CLOSE_PCBA_Pin);
  state_PCBA = check_PCBA;
  old_PCBA = state_PCBA;
  //----------------------------------------------------------
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, RX_Data, SizeOfBuff);
  __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  //-------------Check PCBA-----------------------------------------
	  check_PCBA = HAL_GPIO_ReadPin(MCU_CLOSE_PCBA_GPIO_Port, MCU_CLOSE_PCBA_Pin);
	  if (check_PCBA != old_PCBA) {
		  old_PCBA = check_PCBA;
		  debounceTime = HAL_GetTick();
	  }
	  if ((HAL_GetTick() - debounceTime) > debounceDelay) {
		  if (check_PCBA != state_PCBA) {
			  if (check_PCBA == GPIO_PIN_SET) {
				  NVIC_SystemReset();
			  }
	          state_PCBA = check_PCBA;
	          isReceived = 0x00;
		  }
	  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	//-------------------------------------------------------------
	if (isReceived == 0xFF) {
		//---  INIT_ALL\n  -----------------
		if ((RX_Data[0] == 'I')&&(RX_Data[1] == 'N')&&(RX_Data[2] == 'I')&&(RX_Data[3] == 'T')) {
			Init_All_Channel();
			lenOftempChar = sprintf(tempChar, "%s", "INIT_ALL_OK\n");
		}
	    else if ((RX_Data[0] == 'S')&&(RX_Data[1] == 'T')) {
	    	//---  ST_PCBA?\n  --->  PCBA_CLOSE\n     --->  PCBA_OPEN\n
	        if ((RX_Data[3] == 'P')&&(RX_Data[4] == 'C')&&(RX_Data[5] == 'B')&&(RX_Data[6] == 'A')) {
	        	if (GPIO_PIN_RESET == state_PCBA) {
	        		lenOftempChar = sprintf(tempChar, "%s", "PCBA_CLOSE\n");
	        	}
	            else {
	            	lenOftempChar = sprintf(tempChar, "%s", "PCBA_OPEN\n");
	            }
	        }
	        //---  ST_FIXT?\n  --->  FIXTURE_CLOSE\n  --->  FIXTURE_OPEN\n
	        else if ((RX_Data[3] == 'F')&&(RX_Data[4] == 'I')&&(RX_Data[5] == 'X')&&(RX_Data[6] == 'T')) {
	        	if (GPIO_PIN_RESET == HAL_GPIO_ReadPin(MCU_CLOSE_FT_GPIO_Port, MCU_CLOSE_FT_Pin)) {
	        		lenOftempChar = sprintf(tempChar, "%s", "FIXTURE_CLOSE\n");
	            }
	            else {
	            	lenOftempChar = sprintf(tempChar, "%s", "FIXTURE_OPEN\n");
	            }
	        }
	    }
	    else if ((RX_Data[0] == 'M')&&(RX_Data[1] == 'L')&&(RX_Data[2] == 'X')) {
	    	if ((RX_Data[4] == 'I')&&(RX_Data[5] == 'N')&&(RX_Data[6] == 'I')&&(RX_Data[7] == 'T')) {
	    		if (HAL_OK == MLX90393_SensorInit()) {
	    			lenOftempChar = sprintf(tempChar, "%s", "MLX903393 Init OK\n");
	    		}
	    		else {
	    			lenOftempChar = sprintf(tempChar, "%s", "MLX903393 Sensor Error\n");
	    		}
	    	}
	    	//---  MLX_READ\n  ------>  X = xx.xx, Y = yy.yy, Z = zz.zz, T = tt.tt\n
	    	else if ((RX_Data[4] == 'R')&&(RX_Data[5] == 'E')&&(RX_Data[6] == 'A')&&(RX_Data[7] == 'D')) {
	    		if (HAL_OK == MLX90393_SensorRead(&x, &y, &z, &t)) {
	    			lenOftempChar = sprintf(tempChar, "X = %.2f, Y = %.2f, Z = %.2f, T = %.2f\n", x, y, z, t);
	    			//lenOftempChar = sprintf(tempChar, "%s", "MLX903393 Read OK\n");
	    		}
	    		else {
	    			lenOftempChar = sprintf(tempChar, "%s", "MLX903393 Sensor Error\n");
	    		}
	    	}
	    	else if ((RX_Data[4] == 'g')&&(RX_Data[5] == 'e')&&(RX_Data[6] == 't')) {
	    		//---  MLX_getX\n  ------>  X = xx.xx\n
	    		if (RX_Data[7] == 'X') {
	    			lenOftempChar = sprintf(tempChar, "X = %.2f\n", x);
	    		}
	    		//---  MLX_getY\n  ------>  Y = xx.xx\n
	    		else if (RX_Data[7] == 'Y') {
	    			lenOftempChar = sprintf(tempChar, "Y = %.2f\n", y);
	    		}
	    		//---  MLX_getZ\n  ------>  Z = xx.xx\n
	    		else if (RX_Data[7] == 'Z') {
	    			lenOftempChar = sprintf(tempChar, "Z = %.2f\n", z);
	    		}
	    		//---  MLX_getT\n  ------>  T = xx.xx\n
	    		else if (RX_Data[7] == 'T') {
	    			lenOftempChar = sprintf(tempChar, "T = %.2f\n", t);
	    		}
	    	}

	    }
	    //---  RL_xx_ON\n  ---  RL_xx_OF\n  --->  RL_xx_OK\n
	    else if ((RX_Data[0] == 'R')&&(RX_Data[1] == 'L')) {
	    	//------Identify Relays------------------------------------
	        numberRL = 0;
	        for (uint8_t i = 3; i < 5; i++) {
	        	numberRL = numberRL*10 + RX_Data[i] - 48;
	  		}
	        //------Identify State Output------------------------------
	        if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'N')) {				// ON
	        	outputState = GPIO_PIN_SET;
	        }
	        else if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'F')) {			// OF
	        	outputState = GPIO_PIN_RESET;
	        }
	        //-----------------------------------------------------
	        if (HAL_OK == RelayOut(numberRL, outputState)) {
	        	lenOftempChar = sprintf(tempChar, "%s", "RelayOut_xx_OK\n");
	        }
	        else {
	        	lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	        }
	    }
	    else {
	    	lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	    }
		HAL_UART_Transmit_IT(&huart1, (uint8_t *) tempChar, lenOftempChar);
		isReceived = 0x00;
	}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.Prediv1Source = RCC_PREDIV1_SOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL2.PLL2State = RCC_PLL_NONE;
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

  /** Configure the Systick interrupt time
  */
  __HAL_RCC_PLLI2S_ENABLE();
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
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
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
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, LED_USER_Pin|OUT_SPI_nCS_SCK_Pin|OUT_SPI_MOSI_MISO_Pin|OUT_SPI_DRY_TRG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(OUT_CURRENT_PCBA_GPIO_Port, OUT_CURRENT_PCBA_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_PSU_PCBA_Pin|OUT_DMM_VDD_Pin|OUT_DMM_PS_ON_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : SW_USER_Pin MCU_INT_DRY_Pin MCU_CLOSE_FT_Pin MCU_CLOSE_PCBA_Pin */
  GPIO_InitStruct.Pin = SW_USER_Pin|MCU_INT_DRY_Pin|MCU_CLOSE_FT_Pin|MCU_CLOSE_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_USER_Pin MCU_SPI_nCS_Pin OUT_SPI_nCS_SCK_Pin OUT_SPI_MOSI_MISO_Pin
                           OUT_SPI_DRY_TRG_Pin */
  GPIO_InitStruct.Pin = LED_USER_Pin|MCU_SPI_nCS_Pin|OUT_SPI_nCS_SCK_Pin|OUT_SPI_MOSI_MISO_Pin
                          |OUT_SPI_DRY_TRG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : OUT_CURRENT_PCBA_Pin */
  GPIO_InitStruct.Pin = OUT_CURRENT_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OUT_CURRENT_PCBA_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_PSU_PCBA_Pin OUT_DMM_VDD_Pin OUT_DMM_PS_ON_Pin */
  GPIO_InitStruct.Pin = OUT_PSU_PCBA_Pin|OUT_DMM_VDD_Pin|OUT_DMM_PS_ON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
	if (huart->Instance == huart1.Instance) {
		if (Size == SizeOfBuff) {
			isReceived = 0xFF;
		}
		HAL_UARTEx_ReceiveToIdle_DMA(huart, RX_Data, SizeOfBuff);
		__HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);
	}
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

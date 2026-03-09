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
#include <string.h>
#include <stdio.h>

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
UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;

/* USER CODE BEGIN PV */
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
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Init_All_Channel(void) {
	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOC, OUT_PSU_VBAT_Pin|OUT_PSU_VBUSIN_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
	                        |OUT_TP27_Pin|OUT_TP52_Pin|OUT_TP53_Pin|OUT_TP28_Pin
	                        |OUT_TP54_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOD, OUT_PSU_OUT3_Pin|OUT_DMM_PS_ON_Pin|OUT_TP29_Pin, GPIO_PIN_RESET);

	/*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOB, OUT_UART_Pin|OUT_PROG_Pin|OUT_TP19_Pin|OUT_TP24_Pin
	                        |OUT_TP25_Pin|OUT_TP33_Pin|OUT_TP34_Pin, GPIO_PIN_RESET);
}
//--------TestPoint------------------------------------------
uint8_t TestPoint(uint8_t channel, uint8_t state) {
	//------Process data Received------------------------------
	switch (channel) {
  		case 19: HAL_GPIO_WritePin(OUT_TP19_GPIO_Port, OUT_TP19_Pin, state);
				break;
  		case 24: HAL_GPIO_WritePin(OUT_TP24_GPIO_Port, OUT_TP24_Pin, state);
				break;
  		case 25: HAL_GPIO_WritePin(OUT_TP25_GPIO_Port, OUT_TP25_Pin, state);
				break;
  		case 27: HAL_GPIO_WritePin(OUT_TP27_GPIO_Port, OUT_TP27_Pin, state);
				break;
  		case 28: HAL_GPIO_WritePin(OUT_TP28_GPIO_Port, OUT_TP28_Pin, state);
				break;
  		case 29: HAL_GPIO_WritePin(OUT_TP29_GPIO_Port, OUT_TP29_Pin, state);
				break;
  		case 33: HAL_GPIO_WritePin(OUT_TP33_GPIO_Port, OUT_TP33_Pin, state);
				break;
  		case 34: HAL_GPIO_WritePin(OUT_TP34_GPIO_Port, OUT_TP34_Pin, state);
  				break;
  		case 52: HAL_GPIO_WritePin(OUT_TP52_GPIO_Port, OUT_TP52_Pin, state);
  				break;
  		case 53: HAL_GPIO_WritePin(OUT_TP53_GPIO_Port, OUT_TP53_Pin, state);
  				break;
  		case 54: HAL_GPIO_WritePin(OUT_TP54_GPIO_Port, OUT_TP54_Pin, state);
  				break;
  		default: return HAL_ERROR;
            	break;
	}
	return HAL_OK;
}
//--------RelayOut------------------------------------------
uint8_t RelayOut(uint8_t channel, uint8_t state) {
	//------Process data Received------------------------------
	switch (channel) {
		case 1: HAL_GPIO_WritePin(OUT_CURRENT_PCBA_GPIO_Port, OUT_CURRENT_PCBA_Pin, state);
				break;
		case 2: HAL_GPIO_WritePin(OUT_DMM_PS_ON_GPIO_Port, OUT_DMM_PS_ON_Pin, state);
				break;
		case 4: HAL_GPIO_WritePin(OUT_PSU_VBUSIN_GPIO_Port, OUT_PSU_VBUSIN_Pin, state);
				break;
		case 5: HAL_GPIO_WritePin(OUT_PSU_OUT3_GPIO_Port, OUT_PSU_OUT3_Pin, state);
				break;
		case 6: HAL_GPIO_WritePin(OUT_PSU_VBAT_GPIO_Port, OUT_PSU_VBAT_Pin, state);
				break;
		//------OUT_UART---------------------------------------------------
		case 18: HAL_GPIO_WritePin(OUT_UART_GPIO_Port, OUT_UART_Pin, state);
				break;
		case 19: HAL_GPIO_WritePin(OUT_UART_GPIO_Port, OUT_UART_Pin, state);
				break;
		//------OUT_PROG---------------------------------------------------
		case 20: HAL_GPIO_WritePin(OUT_PROG_GPIO_Port, OUT_PROG_Pin, state);
				break;
		case 21: HAL_GPIO_WritePin(OUT_PROG_GPIO_Port, OUT_PROG_Pin, state);
				break;
		case 22: HAL_GPIO_WritePin(OUT_PROG_GPIO_Port, OUT_PROG_Pin, state);
				break;
		default: return HAL_ERROR;
            	break;
	}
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
	          else {
	        	  lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	          }
	      }
	      else {
	    	  //------Identify State Output------------------------------
	          if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'N')) {				     // ON
	        	  outputState = GPIO_PIN_SET;
	          }
	          else if ((RX_Data[6] == 'O')&&(RX_Data[7] == 'F')) {			 // OF
	        	  outputState = GPIO_PIN_RESET;
	          }
	          //------Identify Relays------------------------------------
	          numberRL = 0;
	          for (uint8_t i = 3; i < 5; i++) {
	        	  numberRL = numberRL*10 + RX_Data[i] - 48;
	          }
	          //---  TP_xx_ON\n  ---  TP_xx_OF\n
	          if ((RX_Data[0] == 'T')&&(RX_Data[1] == 'P')) {				       // TP_xx
	        	  if (HAL_OK == TestPoint(numberRL, outputState)) {
	        		  lenOftempChar = sprintf(tempChar, "%s", "TestPoint_xx_OK\n");
	              }
	              else {
	            	  lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	              }
	          }
	          //---  RL_xx_ON\n  ---  RL_xx_OF\n
	          else if ((RX_Data[0] == 'R')&&(RX_Data[1] == 'L')) {				 // RL_xx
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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, OUT_PSU_VBAT_Pin|OUT_PSU_VBUSIN_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
                          |OUT_TP27_Pin|OUT_TP52_Pin|OUT_TP53_Pin|OUT_TP28_Pin
                          |OUT_TP54_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OUT_PSU_OUT3_Pin|OUT_DMM_PS_ON_Pin|OUT_TP29_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_UART_Pin|OUT_PROG_Pin|OUT_TP19_Pin|OUT_TP24_Pin
                          |OUT_TP25_Pin|OUT_TP33_Pin|OUT_TP34_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : OUT_PSU_VBAT_Pin OUT_PSU_VBUSIN_Pin OUT_CURRENT_PCBA_Pin LED_USER_Pin
                           OUT_TP27_Pin OUT_TP52_Pin OUT_TP53_Pin OUT_TP28_Pin
                           OUT_TP54_Pin */
  GPIO_InitStruct.Pin = OUT_PSU_VBAT_Pin|OUT_PSU_VBUSIN_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
                          |OUT_TP27_Pin|OUT_TP52_Pin|OUT_TP53_Pin|OUT_TP28_Pin
                          |OUT_TP54_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_PSU_OUT3_Pin OUT_DMM_PS_ON_Pin OUT_TP29_Pin */
  GPIO_InitStruct.Pin = OUT_PSU_OUT3_Pin|OUT_DMM_PS_ON_Pin|OUT_TP29_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : MCU_CLOSE_FT_Pin MCU_CLOSE_PCBA_Pin */
  GPIO_InitStruct.Pin = MCU_CLOSE_FT_Pin|MCU_CLOSE_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_UART_Pin OUT_PROG_Pin OUT_TP19_Pin OUT_TP24_Pin
                           OUT_TP25_Pin OUT_TP33_Pin OUT_TP34_Pin */
  GPIO_InitStruct.Pin = OUT_UART_Pin|OUT_PROG_Pin|OUT_TP19_Pin|OUT_TP24_Pin
                          |OUT_TP25_Pin|OUT_TP33_Pin|OUT_TP34_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure peripheral I/O remapping */
  __HAL_AFIO_REMAP_PD01_ENABLE();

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

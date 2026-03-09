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
#include "../../Drivers/LIS2DW12_Lib/lis2dw12_reg.h"
#include "../../Drivers/IQS231B_Lib/IQS231B.h"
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
#define     BOOT_TIME       20 //ms

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c2;

SPI_HandleTypeDef hspi1;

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

/* Initialize Mems Variable */
stmdev_ctx_t dev_ctx;
lis2dw12_reg_t int_route;

static int16_t data_raw_acceleration[3];
static float_t acceleration_mg[3];
static uint8_t whoamI, rst;
//static uint8_t tx_buffer[1000];

/* Initialize Touch Variable */
IQS231B_HandleTypeDef hIQS;
uint8_t touch;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C2_Init(void);
/* USER CODE BEGIN PFP */

static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len);
static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len);
static void platform_delay(uint32_t ms);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Init_All_Channel(void) {
	/*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(GPIOC, OUT_PSU_VSYS_TP3_Pin|OUT_PSU_3V3_ACC_TP1_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
	                          |OUT_DMM_BLUE_TP20_Pin|OUT_I2C_Pin|OUT_SPI_nCS_SCK_Pin|OUT_SPI_MOSI_MISO_Pin
	                          |OUT_ON_GREEN_TP21_Pin|OUT_SPI_GND_Pin|OUT_DMM_GREEN_TP21_Pin, GPIO_PIN_RESET);

	  /*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(GPIOD, OUT_PSU_3V3_CAP_TP2_Pin|OUT_DMM_PS_ON_Pin|OUT_DMM_RED_TP22_Pin, GPIO_PIN_RESET);

	  /*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

	  /*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(OUT_ON_BLUE_TP20_GPIO_Port, OUT_ON_BLUE_TP20_Pin, GPIO_PIN_RESET);

	  /*Configure GPIO pin Output Level */
	  HAL_GPIO_WritePin(GPIOB, OUT_DMM_ACC_TP1_Pin|OUT_ON_RED_TP22_Pin|OUT_DMM_CAP_TP2_Pin|OUT_DMM_VSYS_TP3_Pin
	                          |OUT_I2C_EN_TP23_Pin, GPIO_PIN_RESET);
}
//--------TestPoint------------------------------------------
uint8_t TestPoint(uint8_t channel, uint8_t state) {
  //------Process data Received------------------------------
  switch (channel) {
  	case 1: HAL_GPIO_WritePin(OUT_DMM_ACC_TP1_GPIO_Port, OUT_DMM_ACC_TP1_Pin, state);
			break;
	case 2: HAL_GPIO_WritePin(OUT_DMM_CAP_TP2_GPIO_Port, OUT_DMM_CAP_TP2_Pin, state);
			break;
    case 3: HAL_GPIO_WritePin(OUT_DMM_VSYS_TP3_GPIO_Port, OUT_DMM_VSYS_TP3_Pin, state);
			break;
    case 20:HAL_GPIO_WritePin(OUT_DMM_BLUE_TP20_GPIO_Port, OUT_DMM_BLUE_TP20_Pin, state);
			break;
    case 21:HAL_GPIO_WritePin(OUT_DMM_GREEN_TP21_GPIO_Port, OUT_DMM_GREEN_TP21_Pin, state);
			break;
    case 22:HAL_GPIO_WritePin(OUT_DMM_RED_TP22_GPIO_Port, OUT_DMM_RED_TP22_Pin, state);
			break;
    case 23:HAL_GPIO_WritePin(OUT_I2C_EN_TP23_GPIO_Port, OUT_I2C_EN_TP23_Pin, state);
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
    case 4: HAL_GPIO_WritePin(OUT_PSU_3V3_ACC_TP1_GPIO_Port, OUT_PSU_3V3_ACC_TP1_Pin, state);
			break;
    case 5: HAL_GPIO_WritePin(OUT_PSU_3V3_CAP_TP2_GPIO_Port, OUT_PSU_3V3_CAP_TP2_Pin, state);
			break;
    case 6: HAL_GPIO_WritePin(OUT_PSU_VSYS_TP3_GPIO_Port, OUT_PSU_VSYS_TP3_Pin, state);
			break;
    case 10:HAL_GPIO_WritePin(OUT_I2C_EN_TP23_GPIO_Port, OUT_I2C_EN_TP23_Pin, state);
			break;
    case 14:HAL_GPIO_WritePin(OUT_ON_BLUE_TP20_GPIO_Port, OUT_ON_BLUE_TP20_Pin, state);
			break;
    case 15:HAL_GPIO_WritePin(OUT_ON_GREEN_TP21_GPIO_Port, OUT_ON_GREEN_TP21_Pin, state);
			break;
    case 16:HAL_GPIO_WritePin(OUT_ON_RED_TP22_GPIO_Port, OUT_ON_RED_TP22_Pin, state);
			break;
    case 17:HAL_GPIO_WritePin(OUT_I2C_GPIO_Port, OUT_I2C_Pin, state);
			break;
    case 18:HAL_GPIO_WritePin(OUT_SPI_nCS_SCK_GPIO_Port, OUT_SPI_nCS_SCK_Pin, state);
    		HAL_GPIO_WritePin(OUT_SPI_MOSI_MISO_GPIO_Port, OUT_SPI_MOSI_MISO_Pin, state);
			break;
    case 19:HAL_GPIO_WritePin(OUT_SPI_nCS_SCK_GPIO_Port, OUT_SPI_nCS_SCK_Pin, state);
        	HAL_GPIO_WritePin(OUT_SPI_MOSI_MISO_GPIO_Port, OUT_SPI_MOSI_MISO_Pin, state);
    		break;
    case 20:HAL_GPIO_WritePin(OUT_SPI_GND_GPIO_Port, OUT_SPI_GND_Pin, state);
    		break;
    default: return HAL_ERROR;
            break;
  }
  return HAL_OK;
}

/* Initialize Accelerometer SetModeMeasurement*/
HAL_StatusTypeDef lis2dw12_SetModeMeasurement(void) {
  /* Wait sensor boot time */
  platform_delay(BOOT_TIME);
  /* Check device ID for LIS2DW12 accelerometer */
  lis2dw12_device_id_get(&dev_ctx, &whoamI);
  /* Configure LIS2DW12 accelerometer */
  if (whoamI == LIS2DW12_ID) {
	  /* Restore default configuration */
	  lis2dw12_reset_set(&dev_ctx, PROPERTY_ENABLE);
	  do {
		  lis2dw12_reset_get(&dev_ctx, &rst);
	  } while (rst);

	  // Accel_SetModeMeasurement
	  lis2dw12_reset_set(&dev_ctx, PROPERTY_ENABLE);
	  lis2dw12_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);
	  lis2dw12_full_scale_set(&dev_ctx, LIS2DW12_2g);
	  lis2dw12_filter_path_set(&dev_ctx, LIS2DW12_LPF_ON_OUT);
	  lis2dw12_filter_bandwidth_set(&dev_ctx, LIS2DW12_ODR_DIV_4);
	  lis2dw12_power_mode_set(&dev_ctx, LIS2DW12_CONT_LOW_PWR_LOW_NOISE_12bit);
	  lis2dw12_data_rate_set(&dev_ctx, LIS2DW12_XL_ODR_100Hz);
	  return HAL_OK;
  }
  else {
	  return HAL_ERROR;
  }
}

/* Initialize Accelerometer SetModeStandby*/
HAL_StatusTypeDef lis2dw12_SetModeStandby(void) {
  /* Wait sensor boot time */
  platform_delay(BOOT_TIME);
  /* Check device ID for LIS2DW12 accelerometer */
  lis2dw12_device_id_get(&dev_ctx, &whoamI);
  /* Configure LIS2DW12 accelerometer */
  if (whoamI == LIS2DW12_ID) {
	  /* Restore default configuration */
	  lis2dw12_reset_set(&dev_ctx, PROPERTY_ENABLE);
	  do {
		  lis2dw12_reset_get(&dev_ctx, &rst);
	  } while (rst);

	  // Accel_SetModeStandby
	  lis2dw12_reset_set(&dev_ctx, PROPERTY_ENABLE);
	  lis2dw12_full_scale_set(&dev_ctx, LIS2DW12_2g);
	  lis2dw12_power_mode_set(&dev_ctx, LIS2DW12_CONT_LOW_PWR_12bit);
	  lis2dw12_data_rate_set(&dev_ctx, LIS2DW12_XL_ODR_1Hz6_LP_ONLY);
	  lis2dw12_filter_path_set(&dev_ctx, LIS2DW12_HIGH_PASS_ON_OUT);
	  lis2dw12_wkup_dur_set(&dev_ctx, 0x00);
	  lis2dw12_wkup_threshold_set(&dev_ctx, 0x04);
	  lis2dw12_pin_polarity_set(&dev_ctx, LIS2DW12_ACTIVE_LOW);

	  /* Enable interrupt generation on WU INT1 pin. */
	  lis2dw12_pin_int1_route_get(&dev_ctx, &int_route.ctrl4_int1_pad_ctrl);
	  int_route.ctrl4_int1_pad_ctrl.int1_wu = PROPERTY_ENABLE;
	  lis2dw12_pin_int1_route_set(&dev_ctx, &int_route.ctrl4_int1_pad_ctrl);
	  return HAL_OK;
  }
  else {
	  return HAL_ERROR;
  }
}

/* Read Accelerometer Raw data*/
HAL_StatusTypeDef lis2dw12_ReadRawData(void) {
  uint8_t reg = 0;
  // Read output only if new value is available
  lis2dw12_flag_data_ready_get(&dev_ctx, &reg);

  if (reg) {
	  //Read acceleration data
	  memset(data_raw_acceleration, 0x00, 3 * sizeof(int16_t));
	  lis2dw12_acceleration_raw_get(&dev_ctx, data_raw_acceleration);
	  //acceleration_mg[0] = lis2dw12_from_fs8_lp1_to_mg(data_raw_acceleration[0]);
	  //acceleration_mg[1] = lis2dw12_from_fs8_lp1_to_mg(data_raw_acceleration[1]);
	  //acceleration_mg[2] = lis2dw12_from_fs8_lp1_to_mg(data_raw_acceleration[2]);
	  acceleration_mg[0] = lis2dw12_from_fs2_to_mg(data_raw_acceleration[0]);
	  acceleration_mg[1] = lis2dw12_from_fs2_to_mg(data_raw_acceleration[1]);
	  acceleration_mg[2] = lis2dw12_from_fs2_to_mg(data_raw_acceleration[2]);
	  return HAL_OK;
  }
  else {
	  return HAL_ERROR;
  }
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
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */
  check_PCBA = HAL_GPIO_ReadPin(MCU_CLOSE_PCBA_GPIO_Port, MCU_CLOSE_PCBA_Pin);
  state_PCBA = check_PCBA;
  old_PCBA = state_PCBA;
  //----------------------------------------------------------
  HAL_UARTEx_ReceiveToIdle_DMA(&huart1, RX_Data, SizeOfBuff);
  __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);

  /* Initialize Mems driver interface */
  dev_ctx.write_reg = platform_write;
  dev_ctx.read_reg = platform_read;
  dev_ctx.mdelay = platform_delay;
  dev_ctx.handle = &hspi1;

  /* Initialize Touch driver interface */
  IQS231B_Init(&hIQS, &hi2c2);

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
	      else if ((RX_Data[0] == 'L')&&(RX_Data[1] == 'I')&&(RX_Data[2] == 'S')) {
	    	  //---------LIS_STBY\n---------------------------------------------------
	    	  if ((RX_Data[4] == 'S')&&(RX_Data[5] == 'T')&&(RX_Data[6] == 'B')&&(RX_Data[7] == 'Y')) {
	    		  if (HAL_OK == lis2dw12_SetModeStandby()) {
	    			  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 SetModeStandby OK\n");
	    	  	  }
	    	  	  else {
	    	  		  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 Sensor Error\n");
	    	  	  }
	    	  }
	    	  //---------LIS_MEAS\n---------------------------------------------------
	    	  else if ((RX_Data[4] == 'M')&&(RX_Data[5] == 'E')&&(RX_Data[6] == 'A')&&(RX_Data[7] == 'S')) {
	    		  if (HAL_OK == lis2dw12_SetModeMeasurement()) {
	    			  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 SetModeMeasurement OK\n");
	    	  	  }
	    	  	  else {
	    	  		  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 Sensor Error\n");
	    	  	  }
	    	  }
	    	  //---------LIS_READ\n  ------>  X = xx.xx, Y = yy.yy, Z = zz.zz\n
	    	  else if ((RX_Data[4] == 'R')&&(RX_Data[5] == 'E')&&(RX_Data[6] == 'A')&&(RX_Data[7] == 'D')) {
	    		  if (HAL_OK == lis2dw12_ReadRawData()) {
	    			  lenOftempChar = sprintf(tempChar, "X = %.2f, Y = %.2f, Z = %.2f\n", acceleration_mg[0], acceleration_mg[1], acceleration_mg[2]);
//	    			  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 SetModeMeasurement OK\n");
	    		  }
	    		  else {
	    			  lenOftempChar = sprintf(tempChar, "%s", "LIS2DW12 Sensor Error\n");
	    		  }
	    	  }
	    	  else if ((RX_Data[4] == 'g')&&(RX_Data[5] == 'e')&&(RX_Data[6] == 't')) {
	    		  //---  LIS_getX\n  ------>  X = xx.xx\n
	    		  if (RX_Data[7] == 'X') {
	    			  lenOftempChar = sprintf(tempChar, "X = %.2f\n", acceleration_mg[0]);
	    	  	  }
	    	  	  //---  LIS_getY\n  ------>  Y = xx.xx\n
	    	  	  else if (RX_Data[7] == 'Y') {
	    	  		  lenOftempChar = sprintf(tempChar, "Y = %.2f\n", acceleration_mg[1]);
	    	  	  }
	    	  	  //---  LIS_getZ\n  ------>  Z = xx.xx\n
	    	  	  else if (RX_Data[7] == 'Z') {
	    	  		  lenOftempChar = sprintf(tempChar, "Z = %.2f\n", acceleration_mg[2]);
	    	  	  }
	    	  	  else {
	    	  		  lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	    	  	  }
	    	  }
	    	  else {
	    		  lenOftempChar = sprintf(tempChar, "%s", "Wrong Command\n");
	    	  }
	      }
	      else if ((RX_Data[0] == 'I')&&(RX_Data[1] == 'Q')&&(RX_Data[2] == 'S')) {
	    	  //---------IQS_READ\n---------------------------------------------------
	    	  if ((RX_Data[4] == 'R')&&(RX_Data[5] == 'E')&&(RX_Data[6] == 'A')&&(RX_Data[7] == 'D')) {
	    		  if (HAL_OK == IQS231B_ReadTouchState(&hIQS, &touch)) {
	    			  lenOftempChar = sprintf(tempChar, "%s", "IQS231B Reading OK\n");
	    	  	  }
	    	  	  else {
	    	  		  lenOftempChar = sprintf(tempChar, "%s", "IQS231B Sensor Error\n");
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
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, OUT_PSU_VSYS_TP3_Pin|OUT_PSU_3V3_ACC_TP1_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
                          |OUT_DMM_BLUE_TP20_Pin|OUT_I2C_Pin|OUT_SPI_nCS_SCK_Pin|OUT_SPI_MOSI_MISO_Pin
                          |OUT_ON_GREEN_TP21_Pin|OUT_SPI_GND_Pin|OUT_DMM_GREEN_TP21_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OUT_PSU_3V3_CAP_TP2_Pin|OUT_DMM_PS_ON_Pin|OUT_DMM_RED_TP22_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(OUT_ON_BLUE_TP20_GPIO_Port, OUT_ON_BLUE_TP20_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OUT_DMM_ACC_TP1_Pin|OUT_ON_RED_TP22_Pin|OUT_DMM_CAP_TP2_Pin|OUT_DMM_VSYS_TP3_Pin
                          |OUT_I2C_EN_TP23_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : OUT_PSU_VSYS_TP3_Pin OUT_PSU_3V3_ACC_TP1_Pin OUT_CURRENT_PCBA_Pin LED_USER_Pin
                           MCU_SPI_nCS_Pin OUT_DMM_BLUE_TP20_Pin OUT_I2C_Pin OUT_SPI_nCS_SCK_Pin
                           OUT_SPI_MOSI_MISO_Pin OUT_ON_GREEN_TP21_Pin OUT_SPI_GND_Pin OUT_DMM_GREEN_TP21_Pin */
  GPIO_InitStruct.Pin = OUT_PSU_VSYS_TP3_Pin|OUT_PSU_3V3_ACC_TP1_Pin|OUT_CURRENT_PCBA_Pin|LED_USER_Pin
                          |MCU_SPI_nCS_Pin|OUT_DMM_BLUE_TP20_Pin|OUT_I2C_Pin|OUT_SPI_nCS_SCK_Pin
                          |OUT_SPI_MOSI_MISO_Pin|OUT_ON_GREEN_TP21_Pin|OUT_SPI_GND_Pin|OUT_DMM_GREEN_TP21_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_PSU_3V3_CAP_TP2_Pin OUT_DMM_PS_ON_Pin OUT_DMM_RED_TP22_Pin */
  GPIO_InitStruct.Pin = OUT_PSU_3V3_CAP_TP2_Pin|OUT_DMM_PS_ON_Pin|OUT_DMM_RED_TP22_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : MCU_CLOSE_FT_Pin MCU_CLOSE_PCBA_Pin */
  GPIO_InitStruct.Pin = MCU_CLOSE_FT_Pin|MCU_CLOSE_PCBA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : OUT_ON_BLUE_TP20_Pin */
  GPIO_InitStruct.Pin = OUT_ON_BLUE_TP20_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OUT_ON_BLUE_TP20_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : OUT_DMM_ACC_TP1_Pin OUT_ON_RED_TP22_Pin OUT_DMM_CAP_TP2_Pin OUT_DMM_VSYS_TP3_Pin
                           OUT_I2C_EN_TP23_Pin */
  GPIO_InitStruct.Pin = OUT_DMM_ACC_TP1_Pin|OUT_ON_RED_TP22_Pin|OUT_DMM_CAP_TP2_Pin|OUT_DMM_VSYS_TP3_Pin
                          |OUT_I2C_EN_TP23_Pin;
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

/*
 * @brief  Write generic device register (platform dependent)
 *
 * @param  handle    customizable argument. In this examples is used in
 *                   order to select the correct sensor bus handler.
 * @param  reg       register to write
 * @param  bufp      pointer to data to write in register reg
 * @param  len       number of consecutive register to write
 *
 */
static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len) {
  HAL_StatusTypeDef retVal = HAL_ERROR;

  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_RESET);
  HAL_SPI_Transmit(handle, &reg, 1, 1000);
  retVal = HAL_SPI_Transmit(handle, (uint8_t*) bufp, len, 1000);
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

  return retVal;
}

/*
 * @brief  Read generic device register (platform dependent)
 *
 * @param  handle    customizable argument. In this examples is used in
 *                   order to select the correct sensor bus handler.
 * @param  reg       register to read
 * @param  bufp      pointer to buffer that store the data read
 * @param  len       number of consecutive register to read
 *
 */
static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len) {
  HAL_StatusTypeDef retVal = HAL_ERROR;

  reg |= 0x80;
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_RESET);
  HAL_SPI_Transmit(handle, &reg, 1, 1000);
  retVal = HAL_SPI_Receive(handle, bufp, len, 1000);
  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

  return retVal;
}

/*
 * @brief  platform specific delay (platform dependent)
 *
 * @param  ms        delay in ms
 *
 */
static void platform_delay(uint32_t ms) {
  HAL_Delay(ms);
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

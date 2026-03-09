/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SW_USER_Pin GPIO_PIN_13
#define SW_USER_GPIO_Port GPIOC
#define LED_USER_Pin GPIO_PIN_14
#define LED_USER_GPIO_Port GPIOC
#define MCU_SPI_SCK_Pin GPIO_PIN_5
#define MCU_SPI_SCK_GPIO_Port GPIOA
#define MCU_SPI_MISO_Pin GPIO_PIN_6
#define MCU_SPI_MISO_GPIO_Port GPIOA
#define MCU_SPI_MOSI_Pin GPIO_PIN_7
#define MCU_SPI_MOSI_GPIO_Port GPIOA
#define MCU_SPI_nCS_Pin GPIO_PIN_4
#define MCU_SPI_nCS_GPIO_Port GPIOC
#define MCU_INT_DRY_Pin GPIO_PIN_5
#define MCU_INT_DRY_GPIO_Port GPIOC
#define MCU_CLOSE_FT_Pin GPIO_PIN_8
#define MCU_CLOSE_FT_GPIO_Port GPIOC
#define MCU_CLOSE_PCBA_Pin GPIO_PIN_9
#define MCU_CLOSE_PCBA_GPIO_Port GPIOC
#define OUT_SPI_nCS_SCK_Pin GPIO_PIN_10
#define OUT_SPI_nCS_SCK_GPIO_Port GPIOC
#define OUT_SPI_MOSI_MISO_Pin GPIO_PIN_11
#define OUT_SPI_MOSI_MISO_GPIO_Port GPIOC
#define OUT_SPI_DRY_TRG_Pin GPIO_PIN_12
#define OUT_SPI_DRY_TRG_GPIO_Port GPIOC
#define OUT_CURRENT_PCBA_Pin GPIO_PIN_2
#define OUT_CURRENT_PCBA_GPIO_Port GPIOD
#define OUT_PSU_PCBA_Pin GPIO_PIN_3
#define OUT_PSU_PCBA_GPIO_Port GPIOB
#define OUT_DMM_VDD_Pin GPIO_PIN_4
#define OUT_DMM_VDD_GPIO_Port GPIOB
#define OUT_DMM_PS_ON_Pin GPIO_PIN_5
#define OUT_DMM_PS_ON_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

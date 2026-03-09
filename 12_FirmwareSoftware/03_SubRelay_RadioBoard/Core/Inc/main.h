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
#define OUT_PSU_VBAT_Pin GPIO_PIN_13
#define OUT_PSU_VBAT_GPIO_Port GPIOC
#define OUT_PSU_VBUSIN_Pin GPIO_PIN_14
#define OUT_PSU_VBUSIN_GPIO_Port GPIOC
#define OUT_CURRENT_PCBA_Pin GPIO_PIN_15
#define OUT_CURRENT_PCBA_GPIO_Port GPIOC
#define OUT_PSU_OUT3_Pin GPIO_PIN_0
#define OUT_PSU_OUT3_GPIO_Port GPIOD
#define OUT_DMM_PS_ON_Pin GPIO_PIN_1
#define OUT_DMM_PS_ON_GPIO_Port GPIOD
#define LED_USER_Pin GPIO_PIN_0
#define LED_USER_GPIO_Port GPIOC
#define MCU_CLOSE_FT_Pin GPIO_PIN_12
#define MCU_CLOSE_FT_GPIO_Port GPIOB
#define MCU_CLOSE_PCBA_Pin GPIO_PIN_13
#define MCU_CLOSE_PCBA_GPIO_Port GPIOB
#define OUT_UART_Pin GPIO_PIN_14
#define OUT_UART_GPIO_Port GPIOB
#define OUT_PROG_Pin GPIO_PIN_15
#define OUT_PROG_GPIO_Port GPIOB
#define OUT_TP27_Pin GPIO_PIN_6
#define OUT_TP27_GPIO_Port GPIOC
#define OUT_TP52_Pin GPIO_PIN_7
#define OUT_TP52_GPIO_Port GPIOC
#define OUT_TP53_Pin GPIO_PIN_8
#define OUT_TP53_GPIO_Port GPIOC
#define OUT_TP28_Pin GPIO_PIN_9
#define OUT_TP28_GPIO_Port GPIOC
#define MCU_TXD_Pin GPIO_PIN_9
#define MCU_TXD_GPIO_Port GPIOA
#define MCU_RXD_Pin GPIO_PIN_10
#define MCU_RXD_GPIO_Port GPIOA
#define OUT_TP54_Pin GPIO_PIN_12
#define OUT_TP54_GPIO_Port GPIOC
#define OUT_TP29_Pin GPIO_PIN_2
#define OUT_TP29_GPIO_Port GPIOD
#define OUT_TP19_Pin GPIO_PIN_3
#define OUT_TP19_GPIO_Port GPIOB
#define OUT_TP24_Pin GPIO_PIN_4
#define OUT_TP24_GPIO_Port GPIOB
#define OUT_TP25_Pin GPIO_PIN_5
#define OUT_TP25_GPIO_Port GPIOB
#define OUT_TP33_Pin GPIO_PIN_6
#define OUT_TP33_GPIO_Port GPIOB
#define OUT_TP34_Pin GPIO_PIN_7
#define OUT_TP34_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/*
 * IQS231B.h
 *
 *  Created on: May 30, 2025
 *      Author: ThuongNN
 */

#ifndef IQS231B_LIB_IQS231B_H_
#define IQS231B_LIB_IQS231B_H_

#include "stm32f1xx_hal.h" // Replace with your STM32 family header

#define IQS231B_I2C_ADDR          (0x44 << 1) // Default 7-bit address shifted left for HAL

// Registers
#define IQS231B_REG_EVENTS        0x03
#define IQS231B_REG_TOUCH_STATE   0x04
#define IQS231B_REG_PROX_STATE    0x05

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t i2c_addr;
} IQS231B_HandleTypeDef;

HAL_StatusTypeDef IQS231B_Init(IQS231B_HandleTypeDef *hiqs, I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef IQS231B_ReadTouchState(IQS231B_HandleTypeDef *hiqs, uint8_t *touch_state);
HAL_StatusTypeDef IQS231B_ReadProxState(IQS231B_HandleTypeDef *hiqs, uint8_t *prox_state);

#endif /* IQS231B_LIB_IQS231B_H_ */

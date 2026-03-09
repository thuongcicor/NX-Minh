/*
 * IQS231B.c
 *
 *  Created on: May 30, 2025
 *      Author: ThuongNN
 */

#include "iqs231b.h"

HAL_StatusTypeDef IQS231B_Init(IQS231B_HandleTypeDef *hiqs, I2C_HandleTypeDef *hi2c) {
    hiqs->hi2c = hi2c;
    hiqs->i2c_addr = IQS231B_I2C_ADDR;

    // Optional: Add wake-up delay or check for presence
    HAL_Delay(10);

    return HAL_OK;
}

HAL_StatusTypeDef IQS231B_ReadTouchState(IQS231B_HandleTypeDef *hiqs, uint8_t *touch_state) {
    return HAL_I2C_Mem_Read(hiqs->hi2c, hiqs->i2c_addr, IQS231B_REG_TOUCH_STATE,
                             I2C_MEMADD_SIZE_8BIT, touch_state, 1, HAL_MAX_DELAY);
}

HAL_StatusTypeDef IQS231B_ReadProxState(IQS231B_HandleTypeDef *hiqs, uint8_t *prox_state) {
    return HAL_I2C_Mem_Read(hiqs->hi2c, hiqs->i2c_addr, IQS231B_REG_PROX_STATE,
                             I2C_MEMADD_SIZE_8BIT, prox_state, 1, HAL_MAX_DELAY);
}


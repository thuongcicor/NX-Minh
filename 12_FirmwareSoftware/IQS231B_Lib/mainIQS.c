/*
 * mainIQS.c
 *
 *  Created on: May 30, 2025
 *      Author: ThuongNN
 */


#include "iqs231b.h"

extern I2C_HandleTypeDef hi2c1;
IQS231B_HandleTypeDef hIQS;

void app_init(void) {
    IQS231B_Init(&hIQS, &hi2c1);
}

void app_loop(void) {
    uint8_t touch, prox;
    IQS231B_ReadTouchState(&hIQS, &touch);
    IQS231B_ReadProxState(&hIQS, &prox);

    if (touch)
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); // Example output
    HAL_Delay(100);
}

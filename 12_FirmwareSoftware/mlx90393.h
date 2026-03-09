#ifndef MLX90393_H
#define MLX90393_H

#include <stdint.h>
#include <stdbool.h>
// #include "..\..\Drivers\STM32F1xx_HAL_Driver\Inc\stm32f1xx_hal.h"  // Adjust this include for your STM32 family
#include "stm32f1xx_hal.h"

#define MLX90393_DEFAULT_ADDR (0x0C)
#define MLX90393_AXIS_X       (0x01)
#define MLX90393_AXIS_Y       (0x02)
#define MLX90393_AXIS_Z       (0x04)
#define MLX90393_AXIS_T       (0x10)
#define MLX90393_AXIS_ALL     (0x0E)
#define MLX90393_AXIS_ALL_WITH_TEMP (MLX90393_AXIS_ALL | MLX90393_AXIS_T)

#define MLX90393_CONF1        (0x00)
#define MLX90393_CONF2        (0x01)
#define MLX90393_CONF3        (0x02)
#define MLX90393_GAIN_SHIFT   (4)

#define MLX90393_STATUS_OK     (0x00)
#define MLX90393_STATUS_SMMODE (0x08)
#define MLX90393_STATUS_RESET  (0x01)
#define MLX90393_STATUS_ERROR  (0xFF)

enum {
  MLX90393_REG_SM = 0x30,
  MLX90393_REG_RM = 0x40,
  MLX90393_REG_RR = 0x50,
  MLX90393_REG_WR = 0x60,
  MLX90393_REG_EX = 0x80,
  MLX90393_REG_RT = 0xF0
};

typedef enum {
  MLX90393_GAIN_5X = 0,
  MLX90393_GAIN_4X,
  MLX90393_GAIN_3X,
  MLX90393_GAIN_2_5X,
  MLX90393_GAIN_2X,
  MLX90393_GAIN_1_67X,
  MLX90393_GAIN_1_33X,
  MLX90393_GAIN_1X
} mlx90393_gain_t;

typedef enum {
  MLX90393_RES_16,
  MLX90393_RES_17,
  MLX90393_RES_18,
  MLX90393_RES_19
} mlx90393_resolution_t;

typedef enum {
  MLX90393_X,
  MLX90393_Y,
  MLX90393_Z
} mlx90393_axis_t;

typedef enum {
  MLX90393_FILTER_0,
  MLX90393_FILTER_1,
  MLX90393_FILTER_2,
  MLX90393_FILTER_3,
  MLX90393_FILTER_4,
  MLX90393_FILTER_5,
  MLX90393_FILTER_6,
  MLX90393_FILTER_7
} mlx90393_filter_t;

typedef enum {
  MLX90393_OSR_0,
  MLX90393_OSR_1,
  MLX90393_OSR_2,
  MLX90393_OSR_3
} mlx90393_oversampling_t;

typedef struct {
  bool use_spi;
  union {
    // I2C_HandleTypeDef *i2c;
    SPI_HandleTypeDef *spi;
  } iface;
  uint8_t i2c_addr;
  GPIO_TypeDef *cs_port;
  uint16_t cs_pin;

  mlx90393_gain_t gain;
  mlx90393_resolution_t res_x, res_y, res_z;
  mlx90393_filter_t dig_filt;
  mlx90393_oversampling_t osr;
} mlx90393_t;

// Init
// bool mlx90393_begin_i2c(mlx90393_t *dev, I2C_HandleTypeDef *i2c, uint8_t addr);
bool mlx90393_begin_spi(mlx90393_t *dev, SPI_HandleTypeDef *spi, GPIO_TypeDef *cs_port, uint16_t cs_pin);

// Configuration
bool mlx90393_reset(mlx90393_t *dev);
bool mlx90393_exit_mode(mlx90393_t *dev);
bool mlx90393_set_gain(mlx90393_t *dev, mlx90393_gain_t gain);
bool mlx90393_set_resolution(mlx90393_t *dev, mlx90393_axis_t axis, mlx90393_resolution_t res);
bool mlx90393_set_filter(mlx90393_t *dev, mlx90393_filter_t filter);
bool mlx90393_set_oversampling(mlx90393_t *dev, mlx90393_oversampling_t osr);

// Data
bool mlx90393_start_measurement(mlx90393_t *dev);
bool mlx90393_read_data(mlx90393_t *dev, float *x, float *y, float *z, float *temperature);

#endif // MLX90393_H

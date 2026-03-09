/*
 * mlx90393.h
 *
 *  Created on: May 23, 2025
 *      Author: ThuongNN
 */

#ifndef MLX90393_LIB_MLX90393_H_
#define MLX90393_LIB_MLX90393_H_

//#ifndef MLX90393_H
//#define MLX90393_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32f1xx_hal.h" // Change to match your STM32 series

//#define MLX90393_CS_LOW()   HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_RESET);
//#define MLX90393_CS_HIGH()  HAL_GPIO_WritePin(MCU_SPI_nCS_GPIO_Port, MCU_SPI_nCS_Pin, GPIO_PIN_SET);

#define MLX90393_DEFAULT_ADDR (0x0C) /* Can also be 0x18, depending on IC */

#define MLX90393_AXIS_ALL (0x0E)      /**< X+Y+Z axis bits for commands. */
#define MLX90393_AXIS_T       (0x01)
#define MLX90393_AXIS_X       (0x02)
#define MLX90393_AXIS_Y       (0x04)
#define MLX90393_AXIS_Z       (0x06)
#define MLX90393_AXIS_ALL_WITH_TEMP (MLX90393_AXIS_ALL | MLX90393_AXIS_T)

#define MLX90393_CONF1 (0x00)         /**< Gain */
#define MLX90393_CONF2 (0x01)         /**< Burst, comm mode */
#define MLX90393_CONF3 (0x02)         /**< Oversampling, filter, res. */
#define MLX90393_CONF4 (0x03)         /**< Sensitivty drift. */
#define MLX90393_GAIN_SHIFT (4)       /**< Left-shift for gain bits. */
#define MLX90393_TREF  (0x24)         /**< TREF */

#define MLX90393_HALL_CONF (0x0C)     /**< Hall plate spinning rate adj. */
#define MLX90393_STATUS_OK (0x00)     /**< OK value for status response. */
#define MLX90393_STATUS_SMMODE (0x08) /**< SM Mode status response. */
#define MLX90393_STATUS_RESET (0x01)  /**< Reset value for status response. */
#define MLX90393_STATUS_ERROR (0xFF)  /**< OK value for status response. */
#define MLX90393_STATUS_MASK (0xFC)   /**< Mask for status OK checks. */

/** Register map. */
enum {
  MLX90393_REG_SB = (0x10),  /**< Start burst mode. */
  MLX90393_REG_SW = (0x20),  /**< Start wakeup on change mode. */
  MLX90393_REG_SM = (0x30),  /**> Start single-meas mode. */
  MLX90393_REG_RM = (0x40),  /**> Read measurement. */
  MLX90393_REG_RR = (0x50),  /**< Read register. */
  MLX90393_REG_WR = (0x60),  /**< Write register. */
  MLX90393_REG_EX = (0x80),  /**> Exit mode. */
  MLX90393_REG_HR = (0xD0),  /**< Memory recall. */
  MLX90393_REG_HS = (0x70),  /**< Memory store. */
  MLX90393_REG_RT = (0xF0),  /**< Reset. */
  MLX90393_REG_NOP = (0x00), /**< NOP. */
};

/** Gain settings for CONF1 register. */
typedef enum mlx90393_gain {
  MLX90393_GAIN_5X = (0x00),
  MLX90393_GAIN_4X,
  MLX90393_GAIN_3X,
  MLX90393_GAIN_2_5X,
  MLX90393_GAIN_2X,
  MLX90393_GAIN_1_67X,
  MLX90393_GAIN_1_33X,
  MLX90393_GAIN_1X
} mlx90393_gain_t;

/** Resolution settings for CONF3 register. */
typedef enum mlx90393_resolution {
  MLX90393_RES_16,
  MLX90393_RES_17,
  MLX90393_RES_18,
  MLX90393_RES_19,
} mlx90393_resolution_t;

/** Axis designator. */
typedef enum mlx90393_axis {
  MLX90393_X,
  MLX90393_Y,
  MLX90393_Z
} mlx90393_axis_t;

/** Digital filter settings for CONF3 register. */
typedef enum mlx90393_filter {
  MLX90393_FILTER_0,
  MLX90393_FILTER_1,
  MLX90393_FILTER_2,
  MLX90393_FILTER_3,
  MLX90393_FILTER_4,
  MLX90393_FILTER_5,
  MLX90393_FILTER_6,
  MLX90393_FILTER_7,
} mlx90393_filter_t;

/** Oversampling settings for CONF3 register. */
typedef enum mlx90393_oversampling {
  MLX90393_OSR_0,
  MLX90393_OSR_1,
  MLX90393_OSR_2,
  MLX90393_OSR_3,
} mlx90393_oversampling_t;

typedef struct mlx90393_data {
	float x;
	float y;
	float z;
	float t;
} mlx90393_data_t;

typedef struct mlx90393 {
  SPI_HandleTypeDef *spi;
  GPIO_TypeDef *cs_port;
  uint16_t cs_pin;
  uint16_t tref;

  mlx90393_gain_t gain;
  mlx90393_resolution_t res_x, res_y, res_z;
  mlx90393_filter_t dig_filt;
  mlx90393_oversampling_t osr;
  mlx90393_data_t _data;
} mlx90393_t;
/**
 * Driver for the Adafruit MLX90393 magnetometer breakout board.
 */
// Configuration
// Public Function
bool mlx90393_init(mlx90393_t *dev, SPI_HandleTypeDef *spi,
									GPIO_TypeDef *cs_port, uint16_t cs_pin);
bool mlx90393_Reset(mlx90393_t *dev);
bool mlx90393_exit_Mode(mlx90393_t *dev);

bool mlx90393_setGain(mlx90393_t *dev, mlx90393_gain_t gain);
enum mlx90393_gain getGain(mlx90393_t *dev);

bool mlx90393_setResolution(mlx90393_t *dev, mlx90393_axis_t axis, mlx90393_resolution_t res);
enum mlx90393_resolution getResolution(mlx90393_t *dev, mlx90393_axis_t axis);

bool mlx90393_setFilter(mlx90393_t *dev, mlx90393_filter_t filter);
enum mlx90393_filter getFilter(mlx90393_t *dev);

bool mlx90393_setOversampling(mlx90393_t *dev, mlx90393_oversampling_t osr);
enum mlx90393_oversampling getOversampling(mlx90393_t *dev);

bool mlx90393_setTrigInt(mlx90393_t *dev, bool state);
bool mlx90393_setTCMP_EN(mlx90393_t *dev, bool state);

bool mlx90393_readData(mlx90393_t *dev);

//bool getEvent(sensors_event_t *event);
//void getSensor(sensor_t *sensor);

// Private Function
bool read_Register(mlx90393_t *dev, uint8_t reg, uint16_t *data);
bool write_Register(mlx90393_t *dev, uint8_t reg, uint16_t data);

uint8_t transceive(mlx90393_t *dev, uint8_t *tx, uint8_t txlen,
									uint8_t *rx, uint8_t rxlen, uint8_t delay_ms);

bool mlx90393_readMeasurement(mlx90393_t *dev);
bool mlx90393_startSingleMeasurement(mlx90393_t *dev);

//enum mlx90393_gain _gain;
//enum mlx90393_resolution _res_x, _res_y, _res_z;
//enum mlx90393_filter _dig_filt;
//enum mlx90393_oversampling _osr;
//int32_t _sensorID = 90393;

//#endif // MLX90393_H

#endif /* MLX90393_LIB_MLX90393_H_ */

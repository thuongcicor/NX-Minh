/*
 * mlx90393.c
 *
 *  Created on: May 23, 2025
 *      Author: ThuongNN
 */

#include "mlx90393.h"
#include <string.h>

/** Lookup table to convert raw values to uT based on [HALLCONF][GAIN_SEL][RES].
 */
const float mlx90393_lsb_lookup[2][8][4][2] = {
    /* HALLCONF = 0xC (default) */
    {
        /* GAIN_SEL = 0, 5x gain */
        {{0.751, 1.210}, {1.502, 2.420}, {3.004, 4.840}, {6.009, 9.680}},
        /* GAIN_SEL = 1, 4x gain */
        {{0.601, 0.968}, {1.202, 1.936}, {2.403, 3.872}, {4.840, 7.744}},
        /* GAIN_SEL = 2, 3x gain */
        {{0.451, 0.726}, {0.901, 1.452}, {1.803, 2.904}, {3.605, 5.808}},
        /* GAIN_SEL = 3, 2.5x gain */
        {{0.376, 0.605}, {0.751, 1.210}, {1.502, 2.420}, {3.004, 4.840}},
        /* GAIN_SEL = 4, 2x gain */
        {{0.300, 0.484}, {0.601, 0.968}, {1.202, 1.936}, {2.403, 3.872}},
        /* GAIN_SEL = 5, 1.667x gain */
        {{0.250, 0.403}, {0.501, 0.807}, {1.001, 1.613}, {2.003, 3.227}},
        /* GAIN_SEL = 6, 1.333x gain */
        {{0.200, 0.323}, {0.401, 0.645}, {0.801, 1.291}, {1.602, 2.581}},
        /* GAIN_SEL = 7, 1x gain */
        {{0.150, 0.242}, {0.300, 0.484}, {0.601, 0.968}, {1.202, 1.936}},
    },

    /* HALLCONF = 0x0 */
    {
        /* GAIN_SEL = 0, 5x gain */
        {{0.787, 1.267}, {1.573, 2.534}, {3.146, 5.068}, {6.292, 10.137}},
        /* GAIN_SEL = 1, 4x gain */
        {{0.629, 1.014}, {1.258, 2.027}, {2.517, 4.055}, {5.034, 8.109}},
        /* GAIN_SEL = 2, 3x gain */
        {{0.472, 0.760}, {0.944, 1.521}, {1.888, 3.041}, {3.775, 6.082}},
        /* GAIN_SEL = 3, 2.5x gain */
        {{0.393, 0.634}, {0.787, 1.267}, {1.573, 2.534}, {3.146, 5.068}},
        /* GAIN_SEL = 4, 2x gain */
        {{0.315, 0.507}, {0.629, 1.014}, {1.258, 2.027}, {2.517, 4.055}},
        /* GAIN_SEL = 5, 1.667x gain */
        {{0.262, 0.422}, {0.524, 0.845}, {1.049, 1.689}, {2.097, 3.379}},
        /* GAIN_SEL = 6, 1.333x gain */
        {{0.210, 0.338}, {0.419, 0.676}, {0.839, 1.352}, {1.678, 2.703}},
        /* GAIN_SEL = 7, 1x gain */
        {{0.157, 0.253}, {0.315, 0.507}, {0.629, 1.014}, {1.258, 2.027}},
    }};

/** Lookup table for conversion time based on [DIF_FILT][OSR].
 */
const float mlx90393_tconv[8][4] = {
    /* DIG_FILT = 0 */
    {1.27, 1.84, 3.00, 5.30},
    /* DIG_FILT = 1 */
    {1.46, 2.23, 3.76, 6.84},
    /* DIG_FILT = 2 */
    {1.84, 3.00, 5.30, 9.91},
    /* DIG_FILT = 3 */
    {2.61, 4.53, 8.37, 16.05},
    /* DIG_FILT = 4 */
    {4.15, 7.60, 14.52, 28.34},
    /* DIG_FILT = 5 */
    {7.22, 13.75, 26.80, 52.92},
    /* DIG_FILT = 6 */
    {13.36, 26.04, 51.38, 102.07},
    /* DIG_FILT = 7 */
    {25.65, 50.61, 100.53, 200.37},
};

static void cs_select(mlx90393_t *dev) {
  if (dev->cs_port)
    HAL_GPIO_WritePin(dev->cs_port, dev->cs_pin, GPIO_PIN_RESET);
}

static void cs_deselect(mlx90393_t *dev) {
  if (dev->cs_port)
    HAL_GPIO_WritePin(dev->cs_port, dev->cs_pin, GPIO_PIN_SET);
}

bool mlx90393_init(mlx90393_t *dev, SPI_HandleTypeDef *spi, GPIO_TypeDef *cs_port, uint16_t cs_pin) {
  memset(dev, 0, sizeof(*dev));
  dev->spi = spi;
  dev->cs_port = cs_port;
  dev->cs_pin = cs_pin;
  cs_deselect(dev);

  if (!mlx90393_exit_Mode(dev))
    return false;

  if (!mlx90393_Reset(dev))
    return false;

  /* Set gain and sensor config. */
  if (!mlx90393_setGain(dev, MLX90393_GAIN_2_5X)) {
    return false;
  }

  /* Set resolution. */
  if (!mlx90393_setResolution(dev, MLX90393_X, MLX90393_RES_16))
    return false;
  if (!mlx90393_setResolution(dev, MLX90393_Y, MLX90393_RES_16))
    return false;
  if (!mlx90393_setResolution(dev, MLX90393_Z, MLX90393_RES_17))
    return false;

  /* Set oversampling. */
  if (!mlx90393_setOversampling(dev, MLX90393_OSR_0))
    return false;

  /* Set TemperatureCompensation. */
  if (!mlx90393_setFilter(dev, MLX90393_FILTER_5))
    return false;

  /* Set Temperature Compensation. */
  if (!mlx90393_setTCMP_EN(dev, false)) {
      return false;
  }

  /* set INT pin to output interrupt */
  if (!mlx90393_setTrigInt(dev, false)) {
    return false;
  }

  return true;
}
/**
 * Perform a mode exit
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_exit_Mode(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_EX};

  /* Perform the transaction. */
  return (transceive(dev, tx, sizeof(tx), NULL, 0, 0) == MLX90393_STATUS_OK);
}

/**
 * Perform a soft reset
 * @return True if the operation succeeded, otherwise false.
 */

bool mlx90393_Reset(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_RT};
  uint16_t val;

  /* Perform the transaction. */
  if (transceive(dev, tx, sizeof(tx), NULL, 0, 5) != MLX90393_STATUS_RESET) {
      return false;
  }
  // Read the temperature reference from register MLX90393_TREF = 0x24
  if (!read_Register(dev, MLX90393_TREF, &val)) {
	  return false;
  }
  dev->tref = val;

  return true;
}

/**
 * Sets the sensor gain to the specified level.
 * @param gain  The gain level to set.
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setGain(mlx90393_t *dev, mlx90393_gain_t gain) {
  uint16_t val;

  if (!read_Register(dev, MLX90393_CONF1, &val)) return false;
  // mask off gain bits
  val &= ~0x0070;
  // set gain bits
  val |= (gain << MLX90393_GAIN_SHIFT);
  dev->gain = gain;

  return write_Register(dev, MLX90393_CONF1, val);
}

/**
 * Gets the current sensor gain.
 *
 * @return An enum containing the current gain level.
 */
mlx90393_gain_t mlx90393_getGain(mlx90393_t *dev) {
  uint16_t val;

  read_Register(dev, MLX90393_CONF1, &val);
  // mask off gain bits
  val &= 0x0070;

  return (mlx90393_gain_t)(val >> 4);
}

/**
 * Sets the sensor resolution to the specified level.
 * @param axis  The axis to set.
 * @param resolution  The resolution level to set.
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setResolution(mlx90393_t *dev, mlx90393_axis_t axis, mlx90393_resolution_t res) {
  uint16_t val;

  if (!read_Register(dev, MLX90393_CONF3, &val)) return false;
  switch (axis) {
	case MLX90393_X:
		val &= ~0x0060; val |= res << 5; dev->res_x = res;
		break;
	case MLX90393_Y:
		val &= ~0x0180; val |= res << 7; dev->res_y = res;
		break;
	case MLX90393_Z:
		val &= ~0x0600; val |= res << 9; dev->res_z = res;
		break;
	default:
		break;
  }

  return write_Register(dev, MLX90393_CONF3, val);
}

/**
 * Gets the current sensor resolution.
 * @param axis  The axis to get.
 * @return An enum containing the current resolution.
 */
mlx90393_resolution_t mlx90393_getResolution(mlx90393_t *dev, mlx90393_axis_t axis) {
  switch (axis) {
  	  case MLX90393_X:
  		  return dev->res_x;
  	  case MLX90393_Y:
  		  return dev->res_y;
  	  case MLX90393_Z:
  		  return dev->res_z;
  	  default:
  			break;
  }

  return dev->res_x;
}

/**
 * Sets the digital filter.
 * @param filter The digital filter setting.
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setFilter(mlx90393_t *dev, mlx90393_filter_t filter) {
  uint16_t val;

  if (!read_Register(dev, MLX90393_CONF3, &val)) return false;
  val &= ~0x1C;
  val |= filter << 2;
  dev->dig_filt = filter;

  return write_Register(dev, MLX90393_CONF3, val);
}

/**
 * Gets the current digital filter setting.
 * @return An enum containing the current digital filter setting.
 */
mlx90393_filter_t mlx90393_getFilter(mlx90393_t *dev) { return dev->dig_filt; }

/**
 * Sets the oversampling.
 * @param oversampling The oversampling value to use.
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setOversampling(mlx90393_t *dev, mlx90393_oversampling_t osr) {
  uint16_t val;

  if (!read_Register(dev, MLX90393_CONF3, &val)) return false;
  val &= ~0x03;
  val |= osr;
  dev->osr = osr;

  return write_Register(dev, MLX90393_CONF3, val);
}

/**
 * Gets the current oversampling setting.
 * @return An enum containing the current oversampling setting.
 */
mlx90393_oversampling_t mlx90393_getOversampling(mlx90393_t *dev) { return dev->osr; }

/**
 * Sets the TRIG_INT pin to the specified function.
 *
 * @param state  'true/1' sets the pin to INT, 'false/0' to TRIG.
 *
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setTrigInt(mlx90393_t *dev, bool state) {
  uint16_t val;

  read_Register(dev, MLX90393_CONF2, &val);

  // mask off trigint bit
  val &= ~0x8000;

  // set trigint bit if desired
  if (state) {
    /* Set the INT, highest bit */
	  val |= 0x8000;
  }

  return write_Register(dev, MLX90393_CONF2, val);
}

/**
 * Sets the TCMP_EN pin to the specified function.
 *
 * @param state  'true/1' sets Enable, 'false/0' to Disable.
 *
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_setTCMP_EN(mlx90393_t *dev, bool state) {
  uint16_t val;

  read_Register(dev, MLX90393_CONF2, &val);

  // mask off TCMP_EN bit
  val &= ~0x0400;

  // set TCMP_EN bit if desired
  if (state) {
    /* Set the TCMP_EN, bit 10 */
	  val |= 0x0400;
  }

  return write_Register(dev, MLX90393_CONF2, val);
}

/**
 * Begin a single measurement on all axes
 *
 * @return True on command success
 */
bool mlx90393_startSingleMeasurement(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_SM | MLX90393_AXIS_ALL_WITH_TEMP};

  /* Set the device to single measurement mode */
  uint8_t stat = transceive(dev, tx, sizeof(tx), NULL, 0, 0);
  if ((stat == MLX90393_STATUS_OK) || (stat == MLX90393_STATUS_SMMODE)) {
	  return true;
  }
  return false;
}

/**
 * Reads data from data register & returns the results.
 *
 * @param x     Pointer to where the 'x' value should be stored.
 * @param y     Pointer to where the 'y' value should be stored.
 * @param z     Pointer to where the 'z' value should be stored.
 *
 * @return True on command success
 */
bool mlx90393_readMeasurement(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_RM | MLX90393_AXIS_ALL_WITH_TEMP};
  uint8_t rx[8] = {0};

  /* Read a single data sample. */
  if (transceive(dev, tx, sizeof(tx), rx, sizeof(rx), 0) != MLX90393_STATUS_OK) {
	  return false;
  }

  int16_t xi, yi, zi;
  uint16_t ti;

  /* Convert data to uT and float. */
  ti = (rx[0] << 8) | rx[1];
  xi = (rx[2] << 8) | rx[3];
  yi = (rx[4] << 8) | rx[5];
  zi = (rx[6] << 8) | rx[7];

  if (dev->res_x == MLX90393_RES_18)
	  xi -= 0x8000;
  else if (dev->res_x == MLX90393_RES_19)
	  xi -= 0x4000;
  if (dev->res_y == MLX90393_RES_18)
	  yi -= 0x8000;
  else if (dev->res_y == MLX90393_RES_19)
	  yi -= 0x4000;
  if (dev->res_z == MLX90393_RES_18)
	  zi -= 0x8000;
  else if (dev->res_z == MLX90393_RES_19)
	  zi -= 0x4000;

  dev->_data.x = (float)xi * mlx90393_lsb_lookup[0][dev->gain][dev->res_x][0];
  dev->_data.y = (float)yi * mlx90393_lsb_lookup[0][dev->gain][dev->res_y][0];
  dev->_data.z = (float)zi * mlx90393_lsb_lookup[0][dev->gain][dev->res_z][1];
  dev->_data.t = 35.0f + (((float)ti - (float)dev->tref)/42.5f);

  return true;
}

/**
 * Performs a single X/Y/Z conversion and returns the results.
 *
 * @param x     Pointer to where the 'x' value should be stored.
 * @param y     Pointer to where the 'y' value should be stored.
 * @param z     Pointer to where the 'z' value should be stored.
 *
 * @return True if the operation succeeded, otherwise false.
 */
bool mlx90393_readData(mlx90393_t *dev) {
  if (!mlx90393_startSingleMeasurement(dev))
	  return false;
  // See MLX90393 Getting Started Guide for fancy formula
  // tconv = f(OSR, DIG_FILT, OSR2, ZYXT)
  // For now, using Table 18 from datasheet
  // Without +10ms delay measurement doesn't always seem to work
  HAL_Delay(mlx90393_tconv[dev->dig_filt][dev->osr] + 10);
  return mlx90393_readMeasurement(dev);
}

bool write_Register(mlx90393_t *dev, uint8_t reg, uint16_t _data) {
  uint8_t tx[4] = {
      MLX90393_REG_WR,
      (uint8_t)(_data >> 8),   // high byte
      (uint8_t)(_data & 0xFF), // low byte
      (uint8_t)(reg << 2)};   // the register itself, shift up by 2 bits!

  /* Perform the transaction. */
  return (transceive(dev, tx, sizeof(tx), NULL, 0, 0) == MLX90393_STATUS_OK);
}

bool read_Register(mlx90393_t *dev, uint8_t reg, uint16_t *_data) {
  uint8_t tx[2] = {
      MLX90393_REG_RR,
      (uint8_t)(reg << 2)}; // the register itself, shift up by 2 bits!

  uint8_t rx[2];

  /* Perform the transaction. */
  if (transceive(dev, tx, sizeof(tx), rx, sizeof(rx), 0) != MLX90393_STATUS_OK) {
	  return false;
  }

  *_data = ((uint16_t)rx[0] << 8) | rx[1];

  return true;
}

/**
 * Performs a full read/write transaction with the sensor.
 *
 * @param txbuf     Pointer the the buffer containing the data to write.
 * @param txlen     The number of bytes to write.
 * @param rxbuf     Pointer to an appropriately large buffer where data read
 *                  back will be written.
 * @param rxlen     The number of bytes to read back (not including the
 *                  mandatory status byte that is always returned).
 *
 * @return The status byte from the IC.
 */
uint8_t transceive(mlx90393_t *dev, uint8_t *tx, uint8_t txlen,
	                                       uint8_t *rx, uint8_t rxlen,
										   uint8_t delay_ms) {
  uint8_t status = 0;
  uint8_t buf[txlen + rxlen + 1];

//  memset(tx + txlen, 0, rxlen + 1);
  cs_select(dev);
  HAL_SPI_TransmitReceive(dev->spi, tx, buf, txlen + rxlen + 1, HAL_MAX_DELAY);
  cs_deselect(dev);
  status = buf[txlen];
  if (rx && rxlen > 0) {
	  memcpy(rx, &buf[txlen + 1], rxlen);
  }
  HAL_Delay(delay_ms);
  /* Mask out bytes available in the status response. */
  return (status >> 2);
}


//uint8_t transceive(mlx90393_t *dev, uint8_t *txbuf, uint8_t txlen,
//                                    uint8_t *rxbuf, uint8_t rxlen,
//								    uint8_t interdelay) {
//  uint8_t status = 0;
//  uint8_t i;
//  uint8_t rxbuf2[rxlen + 2];
//
//  cs_select(dev);
//  HAL_SPI_TransmitReceive(dev->spi, txbuf, rxbuf2, txlen + rxlen + 1, HAL_MAX_DELAY);
//  cs_deselect(dev);
//  status = rxbuf2[0];
//  for (i = 0; i < rxlen; i++) {
//	  rxbuf[i] = rxbuf2[i + 1];
//  }
//  HAL_Delay(interdelay);
//
//  // Mask out bytes available in the status response.
//  return (status >> 2);
//}


/*
static bool write_register(mlx90393_t *dev, uint8_t reg, uint16_t data) {
  uint8_t tx[4] = {MLX90393_REG_WR, data >> 8, data & 0xFF, reg << 2};
  return transceive(dev, tx, 4, NULL, 0, 0) == MLX90393_STATUS_OK;
}

static bool read_register(mlx90393_t *dev, uint8_t reg, uint16_t *data) {
  uint8_t tx[2] = {MLX90393_REG_RR, reg << 2};
  uint8_t rx[2];
  if (transceive(dev, tx, 2, rx, 2, 0) != MLX90393_STATUS_OK)
	  return false;
  *data = (rx[0] << 8) | rx[1];
  return true;
}

bool mlx90393_start_measurement(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_SM | MLX90393_AXIS_ALL_WITH_TEMP};
  uint8_t status = transceive(dev, tx, 1, NULL, 0, 0);
  return status == MLX90393_STATUS_OK || status == MLX90393_STATUS_SMMODE;
}

bool mlx90393_read_data(mlx90393_t *dev, float *x, float *y, float *z, float *temperature) {
  uint8_t tx[1] = {MLX90393_REG_RM | MLX90393_AXIS_ALL_WITH_TEMP};
  uint8_t rx[8];
  if (transceive(dev, tx, 1, rx, 8, 0) != MLX90393_STATUS_OK)
    return false;

  int16_t xi = (rx[0] << 8) | rx[1];
  int16_t yi = (rx[2] << 8) | rx[3];
  int16_t zi = (rx[4] << 8) | rx[5];
  int16_t ti = (rx[6] << 8) | rx[7];

  *x = xi * 0.3f;
  *y = yi * 0.3f;
  *z = zi * 0.3f;

  if (temperature)
    *temperature = ((float)ti / 3.2f) + 25.0f;

  return true;
}
*/




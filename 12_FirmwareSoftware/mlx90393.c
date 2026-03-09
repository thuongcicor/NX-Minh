#include <string.h>
// #include "mlx90393.h"
#include "..\Inc\mlx90393.h"

static void cs_select(mlx90393_t *dev) {
  if (dev->cs_port)
    HAL_GPIO_WritePin(dev->cs_port, dev->cs_pin, GPIO_PIN_RESET);
}

static void cs_deselect(mlx90393_t *dev) {
  if (dev->cs_port)
    HAL_GPIO_WritePin(dev->cs_port, dev->cs_pin, GPIO_PIN_SET);
}

static uint8_t transceive(mlx90393_t *dev, uint8_t *tx, uint8_t txlen, uint8_t *rx, uint8_t rxlen, uint8_t delay_ms) {
  uint8_t status = 0;
  uint8_t buf[16] = {0};

  if (dev->use_spi) {
    cs_select(dev);
    HAL_SPI_TransmitReceive(dev->iface.spi, tx, buf, txlen + rxlen + 1, HAL_MAX_DELAY);
    cs_deselect(dev);
    status = buf[0];
    if (rx && rxlen > 0) {
      memcpy(rx, &buf[txlen], rxlen);
    }
  } else {
    HAL_I2C_Master_Transmit(dev->iface.i2c, dev->i2c_addr << 1, tx, txlen, HAL_MAX_DELAY);
    HAL_Delay(delay_ms);
    if (rxlen > 0) {
      HAL_I2C_Master_Receive(dev->iface.i2c, dev->i2c_addr << 1, buf, rxlen + 1, HAL_MAX_DELAY);
      status = buf[0];
      memcpy(rx, &buf[1], rxlen);
    }
  }

  HAL_Delay(delay_ms);
  return status >> 2;
}

bool mlx90393_begin_i2c(mlx90393_t *dev, I2C_HandleTypeDef *i2c, uint8_t addr) {
  memset(dev, 0, sizeof(*dev));
  dev->use_spi = false;
  dev->iface.i2c = i2c;
  dev->i2c_addr = addr;
  return mlx90393_exit_mode(dev) &&
         mlx90393_reset(dev) &&
         mlx90393_set_gain(dev, MLX90393_GAIN_1X) &&
         mlx90393_set_resolution(dev, MLX90393_X, MLX90393_RES_16) &&
         mlx90393_set_resolution(dev, MLX90393_Y, MLX90393_RES_16) &&
         mlx90393_set_resolution(dev, MLX90393_Z, MLX90393_RES_16) &&
         mlx90393_set_filter(dev, MLX90393_FILTER_7) &&
         mlx90393_set_oversampling(dev, MLX90393_OSR_3);
}

bool mlx90393_begin_spi(mlx90393_t *dev, SPI_HandleTypeDef *spi, GPIO_TypeDef *cs_port, uint16_t cs_pin) {
  memset(dev, 0, sizeof(*dev));
  dev->use_spi = true;
  dev->iface.spi = spi;
  dev->cs_port = cs_port;
  dev->cs_pin = cs_pin;
  cs_deselect(dev);
  return mlx90393_exit_mode(dev) &&
         mlx90393_reset(dev) &&
         mlx90393_set_gain(dev, MLX90393_GAIN_1X) &&
         mlx90393_set_resolution(dev, MLX90393_X, MLX90393_RES_16) &&
         mlx90393_set_resolution(dev, MLX90393_Y, MLX90393_RES_16) &&
         mlx90393_set_resolution(dev, MLX90393_Z, MLX90393_RES_16) &&
         mlx90393_set_filter(dev, MLX90393_FILTER_7) &&
         mlx90393_set_oversampling(dev, MLX90393_OSR_3);
}

bool mlx90393_exit_mode(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_EX};
  return transceive(dev, tx, 1, NULL, 0, 0) == MLX90393_STATUS_OK;
}

bool mlx90393_reset(mlx90393_t *dev) {
  uint8_t tx[1] = {MLX90393_REG_RT};
  return transceive(dev, tx, 1, NULL, 0, 5) == MLX90393_STATUS_RESET;
}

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

bool mlx90393_set_gain(mlx90393_t *dev, mlx90393_gain_t gain) {
  uint16_t val;
  if (!read_register(dev, MLX90393_CONF1, &val)) return false;
  val &= ~0x0070;
  val |= (gain << MLX90393_GAIN_SHIFT);
  dev->gain = gain;
  return write_register(dev, MLX90393_CONF1, val);
}

bool mlx90393_set_resolution(mlx90393_t *dev, mlx90393_axis_t axis, mlx90393_resolution_t res) {
  uint16_t val;
  if (!read_register(dev, MLX90393_CONF3, &val)) return false;
  switch (axis) {
    case MLX90393_X: val &= ~0x0060; val |= res << 5; dev->res_x = res; break;
    case MLX90393_Y: val &= ~0x0180; val |= res << 7; dev->res_y = res; break;
    case MLX90393_Z: val &= ~0x0600; val |= res << 9; dev->res_z = res; break;
  }
  return write_register(dev, MLX90393_CONF3, val);
}

bool mlx90393_set_filter(mlx90393_t *dev, mlx90393_filter_t filter) {
  uint16_t val;
  if (!read_register(dev, MLX90393_CONF3, &val)) return false;
  val &= ~0x1C;
  val |= filter << 2;
  dev->dig_filt = filter;
  return write_register(dev, MLX90393_CONF3, val);
}

bool mlx90393_set_oversampling(mlx90393_t *dev, mlx90393_oversampling_t osr) {
  uint16_t val;
  if (!read_register(dev, MLX90393_CONF3, &val)) return false;
  val &= ~0x03;
  val |= osr;
  dev->osr = osr;
  return write_register(dev, MLX90393_CONF3, val);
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

#include "TSC2007driver.h"
#include <zephyr/logging/log.h>
#include <stdlib.h>

LOG_MODULE_REGISTER(tsc2007, LOG_LEVEL_INF);

int tsc2007_init(const struct device *i2c_dev) {
    if (!device_is_ready(i2c_dev)) {
        LOG_ERR("I2C device not ready");
        return -ENODEV;
    }
    LOG_INF("TSC2007 initialized");
    return 0;
}

static int tsc2007_read_touch(const struct device *i2c_dev, uint8_t command, uint16_t *value) {
    uint8_t tx_buf[1] = { command };
    uint8_t rx_buf[2];
    
    int ret = i2c_write_read(i2c_dev, TSC2007_I2C_ADDRESS, tx_buf, sizeof(tx_buf), rx_buf, sizeof(rx_buf));
    if (ret != 0) {
        LOG_ERR("Failed to read touch data");
        return ret;
    }
    *value = ((rx_buf[0] << 4) | (rx_buf[1] >> 4)); // Combine 8-bit data
    return 0;
}

int tsc2007_read_position(const struct device *i2c_dev, uint16_t *x, uint16_t *y) {
    int ret;
    ret = tsc2007_read_touch(i2c_dev, TSC2007_CMD_XPOS, x);
    if (ret) return ret;

    ret = tsc2007_read_touch(i2c_dev, TSC2007_CMD_YPOS, y);
    if (ret) return ret;

    LOG_INF("Touch position - X: %d, Y: %d", *x, *y);
    return 0;
}

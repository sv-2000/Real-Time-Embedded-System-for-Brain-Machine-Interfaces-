#include "touch_controller.h"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(touch_controller, LOG_LEVEL_INF);

/* Initialize the touch controller */
int touch_controller_init(const struct device *i2c_dev)
{
    if (!device_is_ready(i2c_dev)) {
        LOG_ERR("I2C device not ready");
        return -ENODEV;
    }

    LOG_INF("Touch controller initialized");
    return 0;
}

/* Read touch data from the controller */
bool touch_controller_read(const struct device *i2c_dev, struct touch_point *point)
{
    uint8_t status;
    uint8_t data[4];  // Buffer for X and Y data
    int ret;

    /* Read the touch status */
    ret = i2c_reg_read_byte(i2c_dev, TOUCH_CONTROLLER_I2C_ADDR, TOUCH_REG_STATUS, &status);
    if (ret < 0) {
        LOG_ERR("Failed to read touch status");
        return false;
    }

    if ((status & 0x01) == 0) {  // Example: Check if a touch is detected
        return false;
    }

    /* Read touch coordinates */
    ret = i2c_burst_read(i2c_dev, TOUCH_CONTROLLER_I2C_ADDR, TOUCH_REG_DATA, data, sizeof(data));
    if (ret < 0) {
        LOG_ERR("Failed to read touch data");
        return false;
    }

    point->x = (data[0] << 8) | data[1];
    point->y = (data[2] << 8) | data[3];

    LOG_INF("Touch detected at X: %d, Y: %d", point->x, point->y);
    return true;
}

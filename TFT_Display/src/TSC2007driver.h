#ifndef TSC2007DRIVER_H
#define TSC2007DRIVER_H

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>

// I2C address for TSC2007
#define TSC2007_I2C_ADDRESS 0x48

// Touchscreen commands
#define TSC2007_CMD_XPOS 0x90
#define TSC2007_CMD_YPOS 0xD0

// Function prototypes
int tsc2007_init(const struct device *i2c_dev);
int tsc2007_read_position(const struct device *i2c_dev, uint16_t *x, uint16_t *y);

#endif // TSC2007DRIVER_H

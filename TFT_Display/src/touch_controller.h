#ifndef TOUCH_CONTROLLER_H_
#define TOUCH_CONTROLLER_H_

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/i2c.h>

/* Define touch controller I2C address (modify as per your touch controller specs) */
#define TOUCH_CONTROLLER_I2C_ADDR 0x38

/* Registers specific to your touch controller */
#define TOUCH_REG_STATUS 0x02  /* Example: Status register */
#define TOUCH_REG_DATA   0x03  /* Example: First data register */

/* Structure for touch point data */
struct touch_point {
    uint16_t x;
    uint16_t y;
};

/* Functions to interface with the touch controller */
int touch_controller_init(const struct device *i2c_dev);
bool touch_controller_read(const struct device *i2c_dev, struct touch_point *point);

#endif /* TOUCH_CONTROLLER_H_ */

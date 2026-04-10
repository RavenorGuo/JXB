#ifndef __MYPCA9685_H
#define __MYPCA9685_H

#include "main.h"
#include "freertos.h"
#include "i2c.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// PCA9685 I2C slave address (default when all A0~A5 are GND)
#define PCA9685_ADDR            0x80

// Register definitions
#define PCA9685_MODE1           0x00
#define PCA9685_PRESCALE        0xFE
#define PCA9685_LED0_ON_L       0x06

// Function prototypes
void PCA9685_Init(void);
void PCA9685_WriteReg(uint8_t reg, uint8_t data);
void PCA9685_SetPWM(uint8_t channel, uint16_t on_time, uint16_t off_time);
void PCA9685_SetServoAngle(uint8_t channel, uint16_t angle);

#ifdef __cplusplus
}
#endif

#endif /* __MYPCA9685_H */
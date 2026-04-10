#include "myPCA.h"

void PCA9685_WriteReg(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, PCA9685_ADDR, reg, 1, &data, 1, 100);
}

void PCA9685_Init(void)
{
    PCA9685_WriteReg(PCA9685_MODE1, 0x10);
    HAL_Delay(1);
    PCA9685_WriteReg(PCA9685_PRESCALE, 0x79);
    PCA9685_WriteReg(PCA9685_MODE1, 0x00);
    HAL_Delay(1);
}

void PCA9685_SetPWM(uint8_t channel, uint16_t on_time, uint16_t off_time)
{
    uint8_t reg = PCA9685_LED0_ON_L + 4 * channel;
    uint8_t buf[4];

    buf[0] = on_time & 0xFF;
    buf[1] = (on_time >> 8) & 0xFF;
    buf[2] = off_time & 0xFF;
    buf[3] = (off_time >> 8) & 0xFF;

    HAL_I2C_Mem_Write(&hi2c1, PCA9685_ADDR, reg, 1, buf, 4, 100);
}

void PCA9685_SetServoAngle(uint8_t channel, uint16_t angle)
{
    if(angle > 180) angle = 180;
    uint16_t pwm_val = (angle * 410 / 180) + 102;
    PCA9685_SetPWM(channel, 0, pwm_val);
}

void PCA9685_SetBoardServo(uint8_t servo_num, uint16_t angle)
{
  if(angle > 180) angle = 180;

  uint16_t pwm_val = (angle * 410 / 180) + 102;

  switch(servo_num)
  {
    case 1:  PCA9685_SetPWM(0,  0, pwm_val); break;
    case 2:  PCA9685_SetPWM(2,  0, pwm_val); break;
    case 3:  PCA9685_SetPWM(4,  0, pwm_val); break;
    case 4:  PCA9685_SetPWM(6,  0, pwm_val); break;
    case 5:  PCA9685_SetPWM(8,  0, pwm_val); break;
    case 6:  PCA9685_SetPWM(10, 0, pwm_val); break;
    default: break;
  }
}
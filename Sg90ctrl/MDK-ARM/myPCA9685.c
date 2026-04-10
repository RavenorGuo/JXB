#include "myPCA9685.h"

/**
  * @brief  Write a byte to PCA9685 register
  * @param  reg: Register address
  * @param  data: Data to write
  * @retval None
  */
void PCA9685_WriteReg(uint8_t reg, uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, PCA9685_ADDR, reg, 1, &data, 1, 100);
}

/**
  * @brief  Initialize PCA9685 with 50Hz PWM for servo control
  * @param  None
  * @retval None
  */
void PCA9685_Init(void)
{
    // Enter sleep mode to set prescaler
    PCA9685_WriteReg(PCA9685_MODE1, 0x10);
    HAL_Delay(1);

    // Set prescaler for 50Hz PWM output
    PCA9685_WriteReg(PCA9685_PRESCALE, 0x79);

    // Wake up, restart PWM
    PCA9685_WriteReg(PCA9685_MODE1, 0x00);
    HAL_Delay(1);
}

/**
  * @brief  Set PWM output for a specific channel
  * @param  channel: PCA9685 channel number (0~15)
  * @param  on_time: PWM start time (0~4095)
  * @param  off_time: PWM stop time (0~4095)
  * @retval None
  */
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

/**
  * @brief  Set servo angle (0~180 degrees)
  * @param  channel: Servo channel (0~15)
  * @param  angle: Target angle (0 to 180)
  * @retval None
  */
void PCA9685_SetServoAngle(uint8_t channel, uint16_t angle)
{
    if(angle > 180)
        angle = 180;

    // Convert angle to PWM value (50Hz: 102 ~ 512)
    uint16_t pwm_val = (angle * 410 / 180) + 102;
    PCA9685_SetPWM(channel, 0, pwm_val);
}
/***************************************************************
 * FileName    : drv_sht4x.h
 * Description : sht4x头文件
 * Version     : V1.0
 * Author      : taozhuo
 * Date        :
 * History     :
 **************************************************************/
#include "includes.h"

/***************************************************************
 * Name:   void sht4x_send_cmd(I2C_HandleTypeDef *p_hi2c,uint8_t cmd)
 * Input : I2C句柄，命令
 * Output: void
 * Return: void
 * Author: taozhuo
 * Revise: V1.0
 * Description: 发送数据命令
 ***************************************************************/
void sht4x_send_cmd(I2C_HandleTypeDef *p_hi2c, uint8_t cmd)
{
  uint8_t buf[1];
  buf[0] = cmd;
  HAL_I2C_Master_Transmit(p_hi2c, SHT4X_ADDR_WRITE, buf, 1, HAL_MAX_DELAY);
}

/***************************************************************
 * Name:   void sht4x_init(I2C_HandleTypeDef *p_hi2c)
 * Input : I2C句柄
 * Output: void
 * Return: void
 * Author: taozhuo
 * Revise: V1.0
 * Description: 初始化复位芯片
 ***************************************************************/
void sht4x_init(I2C_HandleTypeDef *p_hi2c)
{
  sht4x_send_cmd(p_hi2c, sht4x_cmd_soft_reset); // 复位芯片
  delay_ms(20);
}

/***************************************************************
 * Name:   void sht4x_read_temp_humi(I2C_HandleTypeDef *p_hi2c, float *p_temp, float *p_humidity)
 * Input : I2C句柄，p_temp温度指针，p_humidity湿度指针
 * Output: void
 * Return: void
 * Author: taozhuo
 * Revise: V1.0
 * Description: 以高精度读取温度和湿度
 ***************************************************************/
void sht4x_read_temp_humi(I2C_HandleTypeDef *p_hi2c, float *p_temp, float *p_humidity)
{
  static uint8_t s_htp_state = 0;
  static uint32_t s_htp_tick = 0;
  switch (s_htp_state)
  {
  case 0: // 发送命令
  {
    sht4x_send_cmd(p_hi2c, sht4x_cmd_measure_hpm);
    s_htp_tick = HAL_GetTick();
    s_htp_state = 1;
    break;
  }
  case 1: // 等待10ms后读取
  {
    if (HAL_GetTick() - s_htp_tick >= 10)
    {
      uint8_t data[6];
      HAL_I2C_Master_Receive(p_hi2c, SHT4X_ADDR_READ, data, 6, 100);
      *p_temp = -45 + 175 * (float)((uint16_t)(data[0] << 8 | data[1])) / 65535.0f;
      *p_humidity = -6 + 125 * (float)((uint16_t)(data[3] << 8 | data[4])) / 65535.0f;
      s_htp_state = 0;
    }
    break;
  }
  }
}

/*********************************************************************************
**                            End of File
*********************************************************************************/

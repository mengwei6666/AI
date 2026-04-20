/***************************************************************
 * FileName    : drv_sht4x.h
 * Description : sht4x头文件
 * Version     : V1.0
 * Author      : taozhuo
 * Date        :
 * History     :
 **************************************************************/
#ifndef _DRV_SHT4X_H_
#define _DRV_SHT4X_H_
#include "includes.h"

#define SHT4X_ADDR_WRITE (0x44 << 1)    // 写入地址
#define SHT4X_ADDR_READ (0x44 << 1) + 1 // 读取地址

typedef enum
{
  sht4x_cmd_measure_hpm = 0xFD, // measure T & RH with high precision (high repeatability)
  sht4x_cmd_measure_mpm = 0xF6, // measure T & RH with medium precision (medium repeatability)
  sht4x_cmd_measure_lam = 0xE0, // measure T & RH with lowest precision (low repeatability)
  sht4x_cmd_read_serial = 0x89, // read serial number
  sht4x_cmd_soft_reset = 0x94,  // soft reset

  sht4x_cmd_200w_1s = 0x39,  // activate heater with 200mW for 1s, including a high precision measurement just before deactivation
  sht4x_cmd_200w_01s = 0x32, // activate heater with 200mW for 0.1s including a high precision measurement just before deactivation
  sht4x_cmd_110w_1s = 0x2F,  // activate heater with 110mW for 1s including a high precision measurement just before deactivation
  sht4x_cmd_110w_01s = 0x24, // activate heater with 110mW for 0.1s including a high precision measurement just before deactivation
  sht4x_cmd_20w_1s = 0x1E,   // activate heater with 20mW for 1s including a high precision measurement just before deactivation
  sht4x_cmd_20w_01s = 0x15,  // activate heater with 20mW for 0.1s including a high precision measurement just before deactivation
} sht4x_command_t;

void sht4x_send_cmd(I2C_HandleTypeDef *p_hi2c, uint8_t cmd);
void sht4x_init(I2C_HandleTypeDef *p_hi2c);
void sht4x_read_temp_humi(I2C_HandleTypeDef *p_hi2c, float *p_temp, float *p_humidity);
#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

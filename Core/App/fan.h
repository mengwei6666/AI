/***************************************************************
 * FileName    : fan.c
 * Description : 风扇控制与处理
 * Version     : V1.0
 * Author      : mw
 * Date        : 20251114
 * History     :
 **************************************************************/
#ifndef _FAN_H_
#define _FAN_H_
#include "includes.h"

#define TEMP_MIN 45 // 起始温度
#define TEMP_MAX 50 // 最高温度

typedef struct
{
  float humi; // sht41采集湿度
  float temp; // sht41采集的温度
} fan_t;
extern fan_t g_fan;

void fan_init(void);
void fan_func(void);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

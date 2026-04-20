/***************************************************************
* FileName    : joystick.h
* Description : 控制摇杆处理
* Version     : V1.0
* Author      : mw
* Date        : 20251119
* History     :
**************************************************************/
#ifndef _JOYSTICK_H_
#define _JOYSTICK_H_
#include "includes.h"

#define ADC_SAMPLE_NUM					100										//采样个数
#define ADC_DMA_SAMPLE_NUM			ADC_SAMPLE_NUM * 2		//DMA采样个数


/* 可配置项 */
#define ENCODER_MAX_DELTA 1000    //单次采样允许的最大脉冲变化，防止抖动或错误数据 
#define ENCODER_SMOOTH_FACTOR 4   //平滑因子：越大越平滑（整数，>=1），默认 4 表示 filtered = (filtered*(F-1)+delta)/F



typedef struct
{
  uint16_t buf[ADC_DMA_SAMPLE_NUM];		//adc获取摇杆数据
  uint16_t x;														//x轴摇杆采集数据
  uint16_t y;														//y轴摇杆采集数据
  int16_t  z;														//y轴摇杆采集数据
}joy_t;
extern joy_t g_joy;


void encoder_process(void);
void joystick_init(void);
#endif
/*****************************************************************************
**                            End of File
******************************************************************************/

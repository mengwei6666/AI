/***************************************************************
* FileName    : led.h
* Description : LED控制模块
* Version     : V1.0
* Author      : mw
* Date        : 20251118
* History     :
**************************************************************/
#ifndef _LED_H_
#define _LED_H_
#include "includes.h"


/* LED索引定义 */
#define LED_POS1  0  // LED 1 的索引
#define LED_POS2  1  // LED 2 的索引
#define LED_POS3  2  // LED 3 的索引
#define LED_HOME  3  // HOME LED 的索引

/* POS LED配置表（仅存储运行标志） */
static const pos_flag_t LED_POS_TARGET[3] = { POS1, POS2, POS3 };

/* 获取POS位置的enable标志（利用pos1/pos2/pos3内存连续的特性） */
#define GET_POS_ENABLE(i)  ((&g_param.pos1)[i].enable)


void led_process(void);
void led_func(void);

#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

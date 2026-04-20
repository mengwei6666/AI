/***************************************************************
* FileName    : drv_led.c
* Description : LED驱动文件
* Version     : v1.0
* Author      : mw
* Date        : 
* History     :
**************************************************************/
#ifndef _DRV_LED_H_
#define _DRV_LED_H_
#include "includes.h"

#define LED_NUM  4 // LED的总数量
#define BLINK_TIME 100 // LED闪烁时间间隔（单位：ms）


/* LED状态管理结构体 */
typedef struct 
{
  uint8_t  id;      // LED的索引（用于识别和控制）
  uint8_t  state;      // 当前LED的状态，true表示点亮，false表示熄灭
  uint32_t interval;   // 闪烁的时间间隔（单位：ms）
  uint32_t last_time;  // 上次闪烁切换的时间
} led_t;
/* 定义一个 LED 状态数组，存储每个LED的状态 */
extern led_t g_leds[LED_NUM];

void led_set(led_t *p_led);
void led_blink(uint8_t id);
void led_init(void);
#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

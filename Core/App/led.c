/***************************************************************
* FileName    : led.c
* Description : LED控制模块
* Version     : V3.0
* Author      : mw
* Date        : 20251212
* History     :
**************************************************************/
#include "includes.h"

/***************************************************************
* Name:   void led_process(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.2
* Description:  LED处理函数，用于更新所有LED的状态
***************************************************************/
void led_process(void)
{
	uint8_t is_running = (g_motor.pos_state.status == RUNNING);
	uint8_t is_arrived = (g_motor.pos_state.status == ARRIVED);
	// POS1/POS2/POS3 LED 处理（索引 0~2）
	for (uint8_t i = 0; i < 3; i++)
	{
		if(g_motor.pos_state.flag == LED_POS_TARGET[i] && is_running)
		{
			led_blink(i);           // 运动中闪烁
		}
		else
		{
			g_leds[i].state = GET_POS_ENABLE(i);  // enabled常亮，否则熄灭
		}
		led_set(&g_leds[i]);
	}
	
	// HOME LED 处理（索引 3）
	uint8_t is_home = (g_motor.pos_state.flag == HOME || g_motor.pos_state.flag == HOME_BACK);
	if (is_home && is_running)
	{
		led_blink(LED_HOME);                       // 运动中闪烁
	}
	else
	{
		g_leds[LED_HOME].state = (is_home && is_arrived);  // 到达常亮，否则熄灭
	}
	led_set(&g_leds[LED_HOME]);
}
/***************************************************************
* Name:   void led_func(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description:  每10ms调用一次，用于更新所有LED的状态
***************************************************************/
void led_func(void)
{
	static uint32_t s_last_time = 0;  // 上次调用时间戳
	if (calc_time(&s_last_time, 10))	// 检查是否到达10ms的间隔
	{
		led_process();		// 调用LED主处理函数，更新LED状态
	}
}

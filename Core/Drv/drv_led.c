/***************************************************************
* FileName    : drv_led.c
* Description : LED驱动文件
* Version     : v1.0
* Author      : mw
* Date        : 
* History     :
**************************************************************/
#include "includes.h"
led_t g_leds[LED_NUM];
/* led 引脚映射表 */
/* 用于将每个LED与其对应的GPIO端口和引脚相关联 */
static const gpio_para_def_t  g_led[LED_NUM] =
{
	{LED_POS1_GPIO_Port,LED_POS1_Pin},
	{LED_POS2_GPIO_Port,LED_POS2_Pin},
	{LED_POS3_GPIO_Port,LED_POS3_Pin},
	{LED_HOME_GPIO_Port,LED_HOME_Pin},
};

/***************************************************************
* Name:   void led_set(led_t *p_led) 
* Input : - index: LED的索引，用于选择哪个LED
*  				- level: 0表示熄灭LED，1表示点亮LED
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description:  控制LED引脚电平（高电平或低电平）
***************************************************************/
void led_set(led_t *p_led) 
{
	HAL_GPIO_WritePin(g_led[p_led->id].p_gpio_port, g_led[p_led->id].gpio_pin, !p_led->state);
}


/***************************************************************
* Name:   void led_blink(uint8_t id)
* Input : id: LED的索引
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description:  LED闪烁控制函数，用于控制指定索引的LED进行闪烁
***************************************************************/
void led_blink(uint8_t id)
{
	if (calc_time(&g_leds[id].last_time, g_leds[id].interval)) //	如果到达闪烁间隔时间，则切换LED状态	
	{
		g_leds[id].state = !g_leds[id].state;
	}
}


/***************************************************************
* Name:   void led_init(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description:  LED模块初始化; 初始化LED的状态、闪烁间隔等
***************************************************************/
void led_init(void)
{
	for (uint8_t i = 0; i < LED_NUM; i++) 
	{
		g_leds[i].id 				 = i;         	// 保存LED的索引
		g_leds[i].state      = true; 				// 默认开启LED
		g_leds[i].interval   = BLINK_TIME;  // 默认闪烁间隔为100ms
		g_leds[i].last_time  = 0;   				// 上次更新时间为0
		led_set(&g_leds[i]);	// 设置LED为关闭状态
	}
}

/*********************************************************************************
**                            End of File
*********************************************************************************/

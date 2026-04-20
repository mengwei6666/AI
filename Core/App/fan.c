/***************************************************************
 * FileName    : fan.c
 * Description : 风扇控制与处理
 * Version     : V1.0
 * Author      : mw
 * Date        : 20251114
 * History     :
 **************************************************************/
#include "includes.h"
fan_t g_fan;

/***************************************************************
 * Name:   uint8_t fan_temp_duty(int16_t temp)
 * Input : temp 当前温度值
 * Output: void
 * Return: 计算出的PWM占空比 (0-100)
 * Author: mw
 * Revise: V1.0
 * Description:根据温度计算风扇占空比 (45-50度线性映射到0-100%)
 ***************************************************************/
void fan_temp_duty(float temp)
{
	uint8_t duty;
	
	// 温度范围限制和线性映射
	if (temp <= TEMP_MIN) 
	{
		duty = 0;
	} 
	else if (temp >= TEMP_MAX) 
	{
		duty = 100;
	} 
	else 		// 线性映射：45°C→0%, 50°C→100%
	{
		duty = (uint8_t)((temp - TEMP_MIN) * 100.0f / (TEMP_MAX - TEMP_MIN));
	}
	__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, duty * 5);
}

/***************************************************************
 * Name:   void fan_init(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:风扇初始化
 ***************************************************************/
void fan_init(void)
{
	HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2); // 风扇开启PWM初始化
}

/***************************************************************
 * Name:   void fan_process(uint8_t duty)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:风扇进程
 ***************************************************************/
void fan_process(void)
{
	sht4x_read_temp_humi(&hi2c2, &g_fan.temp, &g_fan.humi); // 采集温湿度
	fan_temp_duty(g_fan.temp);
}

/***************************************************************
 * Name:   void fan_func(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:风扇功能处理
 ***************************************************************/
void fan_func(void)
{
	static u32 s_fan = 0;
	if (calc_time(&s_fan, 10000))
	{
		fan_process(); // 调用风扇处理函数
	}
}

/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
* FileName    : init.c
* Description : 系统初始化文件
* Version     : v1.0
* Author      : taozhuo
* Date        :
* History     :
**************************************************************/
#include "includes.h"

/***************************************************************
* Name:   void printf_init(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description: 打印初始化参数数值
***************************************************************/
void printf_init(void)
{
	if(g_motor.return_speed == 0) //防止没有接收到数据
	{
		g_motor.return_speed =  4000.f; //单位um/s
	}

	if(g_motor.y_upper == 0)
	{
		g_motor.y_upper = 2700;
	}
	if(g_motor.y_low == 0)
	{
		g_motor.y_low = 300;
	}
	if(g_motor.x_left == 0)
	{
		g_motor.x_left = 600;
	}
	if(g_motor.x_right == 0)
	{
		g_motor.x_right = 2900;
	}

	g_motor.x_init = abs(g_motor.x_right - g_motor.x_left) / 2 + g_motor.x_left;
	g_motor.y_init = abs(g_motor.y_upper - g_motor.y_low ) / 2 + g_motor.y_low;

	g_motor.control_release_flag = true; //默认摇杆控制
	g_motor.pos_status_last = POS2; //默认上一次位置为POS1
	g_motor.gear_status = FINE; //默认细调档位	
	g_motor.work_range = g_motor.fine_work;     // 当前选中移动工作范围
	memset(&g_param.home, 0, sizeof(pos_param_t)); //初始化完成后清零home，等待新的保存
}

/***************************************************************
* Name:   app_init()
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: APP程序初始化
***************************************************************/
void app_init(void)
{
	led_init();										//按键灯初始化(软件配置默认灭，初始化后全亮)
	drv_start();									//外设驱动初始化
	amouse_init();								//amouse初始化(先于电机,接收完整数据)
	update_bootloader_info();			//更新bootloader相关的信息到eeprom中
	param_init(&g_param);	 				//终端参数初始化
	motor_init();									//电机初始化(延时期间处理串口2数据)
 	fan_init();										//风扇初始化
	key_init();										//按键状态初始化
	joystick_init();							//摇杆初始化
	printf_init();								//打印初始化参数数值
	motor_go_home_init();					//上电自动回零
}

/*****************************************************************************
**                            End of File
******************************************************************************/

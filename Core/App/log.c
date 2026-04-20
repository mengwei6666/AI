/***************************************************************
 * FileName    : log.c
 * Description : 日志打印处理
 * Version     : V1.0
 * Author      : mw
 * Date        : 20251118
 * History     :
 **************************************************************/
#include "includes.h"

/***************************************************************
 * Name:   void log_func(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:
 ***************************************************************/
void log_func(void)
{
	static u32 s_log = 0; // 上次接收到数据的时间
	static u32 s_sys_time = 0;
	if (calc_time(&s_log, 3000))
	{
		s_sys_time = HAL_GetTick() / 1000; // 系统运行时间，单位秒
		printf("\r\n****************************************\r\n");
		printf("DATE: %s,TIME: %s\r\n", __DATE__, __TIME__); // 打印编译时间
		printf("sys_time : %d s\r\n", s_sys_time);
		printf("version:%s\r\n", g_param.soft_version); // 打印软件版本号
		printf("sn:%s\r\n", g_param.terminal_sn);       // 打印SN号
		printf("printf:%d\r\n", g_param.print_level);   // 打印串口打印等级
		printf("temp:%.2f humi:%.2f\r\n", g_fan.temp, g_fan.humi);
		printf("left_or_right:%d\r\n", g_motor.left_right_hand); // 左右手模式
		printf("return_speed:%d\r\n", g_motor.return_speed);     // 归零速度
		printf("page : %d\r\n", g_motor.page);                   // 页面
		printf("y_off:%d\r\n", g_motor.y_off);
		printf("z_limit:%d\r\n", g_motor.z_limit);
		printf("control_release_flag: %d\r\n", g_motor.control_release_flag);
		printf("upper: %d low: %d left: %d right: %d\r\n", g_motor.y_upper, g_motor.y_low, g_motor.x_left, g_motor.x_right);
		printf("speed: xfine: %d fine: %d coarse: %d\r\n", g_motor.xfine, g_motor.fine, g_motor.coarse);               // 粗调弹性速度设置
		printf("speed_z: xfine: %d fine: %d coarse: %d\r\n", g_motor.xfine_z, g_motor.fine_z, g_motor.coarse_z);       // 粗调 Z 慢动速度设置
		printf("work: xfine: %d fine: %d coarse: %d\r\n", g_motor.xfine_work, g_motor.fine_work, g_motor.coarse_work); // 粗调工作范围
		switch (g_motor.gear_status)
		{
			case FINE:printf("gear_status: fine %d\r\n", g_motor.work_range);break;
			case X_FINE:printf("gear_status: x_fine %d\r\n", g_motor.work_range);break;
			case COARSE:printf("gear_status: coarse %d\r\n", g_motor.work_range);break;
			default:printf("gear_status: %d (unknown)\r\n", g_motor.gear_status);break;
		}
		switch (g_motor.pos_state.flag)
		{
			case NONE:printf("pos_flag: none\r\n");break;
			case POS1:printf("pos_flag: pos1\r\n");break;
			case POS2:printf("pos_flag: pos2\r\n");break;
			case POS3:printf("pos_flag: pos3\r\n");break;
			case HOME:printf("pos_flag: home\r\n");break;
			case HOME_BACK:printf("pos_flag: home_back\r\n");break;
			default:printf("reign_flag: %d (unknown)\r\n", g_motor.pos_state.flag);break;
		}
		switch (g_motor.pos_state.status)
		{
			case NONE_ARRIVED:printf("pos_status: none_arrived\r\n");break;
			case RUNNING:printf("pos_status: running\r\n");break;
			case ARRIVED:printf("pos_status: arrived\r\n");break;
			default:printf("pos_status: %d (unknown)\r\n", g_motor.pos_state.status);break;
		}
		printf("puls_rate: %.2f\r\n", g_motor_x.puls_rate);
		printf("pos1:%d %d %d %d\r\n", g_param.pos1.enable, g_param.pos1.x_pos, g_param.pos1.y_pos, g_param.pos1.z_pos);
		printf("pos2:%d %d %d %d\r\n", g_param.pos2.enable, g_param.pos2.x_pos, g_param.pos2.y_pos, g_param.pos2.z_pos);
		printf("pos3:%d %d %d %d\r\n", g_param.pos3.enable, g_param.pos3.x_pos, g_param.pos3.y_pos, g_param.pos3.z_pos);
		printf("home:%d %d %d %d\r\n", g_param.home.enable, g_param.home.x_pos, g_param.home.y_pos, g_param.home.z_pos);
		printf("xy_init %d %d\r\n", g_motor.x_init, g_motor.y_init);
		printf("xyz_joy %d %d %d\r\n", g_joy.x, g_joy.y, g_joy.z);
		printf("xyz_pos %d %d %d\r\n", g_motor_x.pos, g_motor_y.pos, g_motor_z.pos);
		printf("xyz_um %.2f %.2f %.2f\r\n", (float)(g_motor_x.pos) / (MOTOR_STEP), (float)(g_motor_y.pos) / (MOTOR_STEP), (float)(g_motor_z.pos) / (MOTOR_STEP));
		printf("****************************************\r\n");
	}
}
/*****************************************************************************
**                            End of File
******************************************************************************/

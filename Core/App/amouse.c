/***************************************************************
* FileName    : amouse.c
* Description : 控制主机与amouse处理功能
* Version     : v1.0
* Author      : mw
* Date        : 20251118
* History     :
**************************************************************/
#include "includes.h"


/***************************返回响应************************************
/***************************************************************
* Name:   gear_ack(uint8_t slave, uint16_t num)
* Input : slave:寄存器地址  num：个数
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:返回状态信息
***************************************************************/
void gear_ack(uint8_t slave, uint16_t num)
{
	if (num != 0x0009) // 检查读取的寄存器数量是否为9
	{
		return;
	}
	uint16_t buf[9] = {0};                                        // 创建寄存器数组（9个元素）
	buf[0] = g_motor.gear_status;                                 // 档位
	buf[1] = g_motor.pos_state.flag;                              // 需要移动到的POS点
	buf[2] = g_motor.pos_state.status;                            // POS位状态
	buf[3] = (uint16_t)((g_motor_x.pos / (MOTOR_STEP)) & 0xFFFF); // x低16位
	buf[4] = (uint16_t)((g_motor_x.pos / (MOTOR_STEP)) >> 16);    // x高16位
	buf[5] = (uint16_t)((g_motor_y.pos / (MOTOR_STEP)) & 0xFFFF); // y低16位
	buf[6] = (uint16_t)((g_motor_y.pos / (MOTOR_STEP)) >> 16);    // y高16位
	buf[7] = (uint16_t)((g_motor_z.pos / (MOTOR_STEP)) & 0xFFFF); // z低16位
	buf[8] = (uint16_t)((g_motor_z.pos / (MOTOR_STEP)) >> 16);    // z高16位
	read_regs_ack(slave, num, buf);
}

/***************************************************************
 * Name:   void uart2_rx_process(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:处理接收缓冲区数据
 ***************************************************************/
void uart2_rx_process(void)
{
	if (!g_uart2_dma.flags)
	{
		return;
	}

	if (g_uart2_dma.len == 0 || g_uart2_dma.len > MAX_UART2_DMA_SIZE) // 简单边界检查
	{
		printf("[amouse_initu2_rx_len = %d]\r\n", g_uart2_dma.len);
		g_uart2_dma.flags = 0; // 清标志以允许下次接收
		return;
	}

	g_uart2_dma.addr = g_uart2_dma.rx[0]; // 获取从机地址
	if (g_uart2_dma.addr != SLA_MAIN)     // 不是主控地址，继续等待
	{
		if (g_uart2_dma.reg != REG_GEAR)
		{
			printf("[u2_rx=%d]:", g_uart2_dma.len);
			for (uint16_t i = 0; i < g_uart2_dma.len; i++)
			{
				printf("0x%02X ", g_uart2_dma.rx[i]);
			}
			printf("\r\n");
		}
		if (((g_uart2_dma.rx[2] << 8) | g_uart2_dma.rx[3]) == REG_USB_SWITCH_CTRL && ((g_uart2_dma.rx[4] << 8) | g_uart2_dma.rx[5]) == USB_CHANNEL_1)
		{
			amouse_upload();
		}
		g_uart2_dma.flags = 0; // 清标志以允许下次接收
		return;
	}
	/* 检查校验是否通过 */ /* TODO: */

	g_uart2_dma.flags = 0;
	g_uart2_dma.cmd = g_uart2_dma.rx[1];                            // 获取功能码
	g_uart2_dma.reg = (g_uart2_dma.rx[2] << 8) | g_uart2_dma.rx[3]; // 获取寄存器地址

	// printf("g_uart2_dma.reg = 0x%04X\r\n", g_uart2_dma.reg);
	if (g_uart2_dma.reg != REG_GEAR)
	{
		printf("[u2_rx=%d]:", g_uart2_dma.len);
		for (uint16_t i = 0; i < g_uart2_dma.len; i++)
		{
			printf("0x%02X ", g_uart2_dma.rx[i]);
		}
		printf("\r\n");
	}
  switch (g_uart2_dma.cmd) // 根据功能码处理不同请求
  {
		case CMDR_REGS: // 读多个寄存器
		{
			g_uart2_dma.reg_num = (g_uart2_dma.rx[4] << 8) | g_uart2_dma.rx[5];
			switch (g_uart2_dma.reg)
			{
				case REG_GEAR: // 档位切换
				{
					gear_ack(g_uart2_dma.addr, g_uart2_dma.reg_num);
					break;
				}
				default:
				{
					printf("[CMDW_REG: unknown reg 0x%04X]\r\n", g_uart2_dma.reg);
					break;
				}
			}
			break;
		}
		case CMDW_REG: 	// 写单个寄存器
		{
			g_uart2_dma.reg_data[0] = (g_uart2_dma.rx[4] << 8) | g_uart2_dma.rx[5];
			switch (g_uart2_dma.reg)
			{
				case REG_USB_SWITCH_CTRL:
				{
					if (g_uart2_dma.reg_data[0] == 0x01)
					{
						amouse_upload();
					}
					break;
				}
				case REG_GEAR:break; // 档位切换
				case REG_Y_OFF:
				{
					g_motor.y_off = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_Z_LIMIT:
				{
					g_motor.z_limit = (int16_t)g_uart2_dma.reg_data[0];
					break;
				}
				case REG_RETURN_SPEED: // 归零速度
				{
					g_motor.return_speed = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_UPPER_LIMIT:
				{
					// 做限制
					g_motor.y_upper = g_uart2_dma.reg_data[0];
					g_motor.y_init = abs(g_motor.y_upper - g_motor.y_low) / 2 + g_motor.y_low;
					break;
				}
				case REG_LOW_LIMIT:
				{

					g_motor.y_low = g_uart2_dma.reg_data[0];
					g_motor.y_init = abs(g_motor.y_upper - g_motor.y_low) / 2 + g_motor.y_low;
					break;
				}
				case REG_LEFT_LIMIT:
				{
					g_motor.x_left = g_uart2_dma.reg_data[0];
					g_motor.x_init = abs(g_motor.x_right - g_motor.x_left) / 2 + g_motor.x_left;
					break;
				}
				case REG_RIGHT_LIMIT:
				{
					g_motor.x_right = g_uart2_dma.reg_data[0];
					g_motor.x_init = abs(g_motor.x_right - g_motor.x_left) / 2 + g_motor.x_left;
					break;
				}
				case REG_LEFT_RIGHT:
				{
					g_motor.left_right_hand = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_COARSE_SPEED:
				{
					g_motor.coarse = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_FINE_SPEED:
				{
					g_motor.fine = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_XFINE_SPEED:
				{
					g_motor.xfine = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_COARSE_Z_SPEED:
				{
					g_motor.coarse_z = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_FINE_Z_SPEED:
				{
					g_motor.fine_z = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_XFINE_Z_SPEED:
				{
					g_motor.xfine_z = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_COARSE_WORK:
				{
					g_motor.coarse_work = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_FINE_WORK:
				{
					g_motor.fine_work = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_XFINE_WORK:
				{
					g_motor.xfine_work = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_UI_WAKE_UP:
				{
					g_motor.ui_wake_up = g_uart2_dma.reg_data[0];
					break;
				}
				case REG_PAGE:// 页面
				{
					g_motor.page = g_uart2_dma.reg_data[0];
					break; 
				}
				default:
				{
					printf("[CMDW_REG: unknown reg 0x%04X]\r\n", g_uart2_dma.reg);
					break;
				}
			}
			write_reg(g_uart2_dma.rx[0], g_uart2_dma.reg, g_uart2_dma.reg_data[0]); // 回应写寄存器请求
			break;
		}
  	case CMDW_REGS: // 写多个寄存器
		{
			g_uart2_dma.reg_num = (g_uart2_dma.rx[4] << 8) | g_uart2_dma.rx[5]; // 寄存器个数
			for (uint8_t i = 0; i < g_uart2_dma.reg_num; i++)
			{
				g_uart2_dma.reg_data[i] = (g_uart2_dma.rx[7 + i * 2] << 8) | g_uart2_dma.rx[8 + i * 2];
			}
			switch (g_uart2_dma.reg)
			{
				case REG_COARSE_WORK: // 粗调工作范围
				{
					g_motor.coarse_work = g_uart2_dma.reg_data[0];
					g_motor.fine_work = g_uart2_dma.reg_data[1];
					g_motor.xfine_work = g_uart2_dma.reg_data[2];
					break;
				}
				case REG_Y_OFF: // Y轴禁止
				{
					g_motor.y_off = g_uart2_dma.reg_data[0];
					g_motor.z_limit = (int32_t)(g_uart2_dma.reg_data[1]) | (int32_t)(g_uart2_dma.reg_data[2] << 16);
					break;
				}
				case REG_UPPER_LIMIT: // 上限位
				{
					g_motor.y_upper = g_uart2_dma.reg_data[0];
					g_motor.y_low = g_uart2_dma.reg_data[1];
					g_motor.x_left = g_uart2_dma.reg_data[2];
					g_motor.x_right = g_uart2_dma.reg_data[3];
					break;
				}
				case REG_COARSE_SPEED: // 粗调弹性速度设置
				{
					g_motor.coarse = g_uart2_dma.reg_data[0]; // 粗调弹性速度设置
					g_motor.fine = g_uart2_dma.reg_data[1];   // 细调弹性速度设置
					g_motor.xfine = g_uart2_dma.reg_data[2];  // 精调弹性速度设置
					break;
				}
				case REG_COARSE_Z_SPEED: // 粗调Z慢动速度设置
				{
					g_motor.coarse_z = g_uart2_dma.reg_data[0]; // 粗调 Z 慢动速度设置
					g_motor.fine_z = g_uart2_dma.reg_data[1];   // 细调 Z 慢动速度设置
					g_motor.xfine_z = g_uart2_dma.reg_data[2];  // 精调 Z 慢动速度设置
					break;
				}
				default:
				{
					printf("[CMDW_REGS: unknown reg 0x%04X]\r\n", g_uart2_dma.reg);
					break;
				}
			}
			break;
		}
		default:
		{
			printf("[amouse: unknown cmd 0x%02X]\r\n", g_uart2_dma.cmd);
			break;
		}
  }
	g_uart2_dma.cmd = 0;     // 功能码
	g_uart2_dma.reg = 0;     // 寄存器
	g_uart2_dma.reg_num = 0; // 寄存器个数
	for (uint8_t i = 0; i < REG_NUM; i++)
	{
		g_uart2_dma.reg_data[i] = 0;
	}
}
/***************************返回响应************************************


/***************************发送请求************************************
/***************************************************************
* Name:   void lcd_wake_up(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:屏幕唤醒
***************************************************************/
void lcd_wake_up(void)
{
	if (g_motor.ui_wake_up)
	{
		static u32 s_lcd_wake_up = 0; // 上次接收到数据的时间
		if (calc_time(&s_lcd_wake_up, LCD_WAKE_UP_TIME * 1000))
		{
			g_motor.ui_wake_up = false;
			write_reg(SLA_LCD, REG_UI_WAKE_UP, ENABLE); // 屏幕唤醒
		}
	}
}

/***************************************************************
 * Name:   void ui_y_off(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:发送Y轴开启状态
 ***************************************************************/
void ui_y_off(void)
{
	if (g_motor.y_off_flag)
	{
		g_motor.y_off_flag = false;
		write_reg(SLA_LCD, REG_Y_OFF, DISENABLE); // 发送Y轴开启状态
	}
}

/***************************************************************
 * Name:   void uart2_tx_process(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:ui参数初始化
 ***************************************************************/
void uart2_tx_process(void)
{
	lcd_wake_up(); // 定时屏幕唤醒
	ui_y_off();    // 发送Y轴开启状态
}
/***************************发送请求************************************

/***************************************************************
* Name:   void uart2_func(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:单机调试串口功能处理
***************************************************************/
void uart2_func(void)
{
	uart2_tx_process(); // 处理发送缓冲区数据
	uart2_rx_process(); // 处理接收缓冲区数据
}
/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
* FileName    : uart1.c
* Description : 控制主机与MCU通信协议处理
* Version     : V1.0
* Author      : taozhuo
* Date        : 20230506
* History     :
**************************************************************/
#include "includes.h"
uart1_dma_t g_uart1_dma;


static volatile u8 s_tx_busy = 0;  // 发送忙标志
static char s_tx_buf[PRINT_BUF_LEN] = {0};  // 发送缓冲区（静态，DMA安全）

/***************************************************************
* Name:   print()
* Input : uart_num:串口号 p_fmt:格式化打印参数
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:串口打印函数
* 						注：不带任务锁，适用于任务创建前和中断中打印；
* 						FreeRTOS在任务创建前或者中断中使用任务锁，任务会卡死或者系统重启
***************************************************************/
void print(char *p_fmt,...)
{
	va_list ap;
	u16 len = 0;
	u32 timeout = 0;

	// 等待上一次发送完成（带超时保护）
	timeout = HAL_GetTick();
	while(s_tx_busy)
	{
		if(HAL_GetTick() - timeout > 100)  // 100ms超时
		{
			s_tx_busy = 0;  // 强制清除忙标志
			break;
		}
	}

	va_start(ap, p_fmt);
	len = vsnprintf(s_tx_buf, PRINT_BUF_LEN, p_fmt, ap);
	va_end(ap);

	if(len > 0 && len < PRINT_BUF_LEN)
	{
		s_tx_busy = 1;
		HAL_UART_Transmit_DMA(&huart1, (u8 *)s_tx_buf, len);
	}
}

/***************************************************************
* Name:   print_tx_complete()
* Description: 发送完成回调，清除忙标志
***************************************************************/
void print_tx_complete(void)
{
	s_tx_busy = 0;
}



/***************************************************************
* Name:   void update_boot_app(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:串口升级指令功能实现
***************************************************************/
void update_boot_app(void)
{
	u16 reg_addr = 0;//寄存器起始地址
	switch (g_uart1_dma.rx[1])
	{
		case 0x05://写1个寄存器
		{
			/*待写数据的寄存器地址*/
			reg_addr = ((u16)g_uart1_dma.rx[2]<<8) + g_uart1_dma.rx[3];

			/*判断寄存器是否可写*/
			if(reg_addr == 0x8000 || reg_addr == 0x8001)//复位指令
			{
				sys_soft_reset();//软件复位
			}
			break;
		}
		default:
		{
			break;
		}
	}

}

/***************************************************************
* Name:   void usb_switch(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description://USB电子开关切换到amouse模式  //0E 05 00 6D 00 01 9D 28
***************************************************************/
void usb_switch(void)
{
	if(g_uart1_dma.rx[2] == 0x00 && g_uart1_dma.rx[3] == 0x6D && g_uart1_dma.rx[4] == 0x00 && g_uart1_dma.rx[5] == 0x01)
	{
		write_reg(SLA_LCD, REG_USB_SWITCH_CTRL, USB_CHANNEL_1); //USB电子开关切换到amouse模式  //0E 05 00 6D 00 01 9D 28
		printf("uart2_send_uapload......\r\n");
	}
}

/***************************************************************
* Name:   void uart1_rx_process(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:串口小工具查询设置SN和串口打印
***************************************************************/
void uart1_rx_process(void)
{
	u16 param_id = 0;//参数ID

	if(g_uart1_dma.rx[0] == 0x48 && g_uart1_dma.rx[1] == 0x43)
	{
		switch (g_uart1_dma.rx[2]) 
		{
			case 0x01:/*参数设置指令*/
			{
				if(g_uart1_dma.rx[3] == 0x0c)//设置SN号
				{
					memcpy(g_param.terminal_sn, &g_uart1_dma.rx[6], 10); // 从第4个字节开始复制20字节到terminal_sn
					g_param.terminal_sn[10] = '\0'; // 确保字符串以null结尾
					printf("Set SN: %s\r\n", g_param.terminal_sn);
					param_save(&g_param);//将校验值存入eeprom
				}
				else if(g_uart1_dma.rx[3] == 0x03)//设置串口打印等级
				{
					g_param.print_level = g_uart1_dma.rx[6];
					printf("Set print_level: %d\r\n", g_param.print_level);
					param_save(&g_param);//将校验值存入eeprom
				}
				break;
			}
			default:break;
		}
	}
}


/***************************************************************
* Name:   void uart1_func(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:单机调试串口功能处理
***************************************************************/
void uart1_func(void)
{
	if(g_uart1_dma.ready)
	{
		g_uart1_dma.ready = 0;
		printf("[u1_rx=%d]:", g_uart1_dma.len);
		for(uint16_t i = 0; i < g_uart1_dma.len; i++)
		{
			printf("0x%02X ", g_uart1_dma.rx[i]);
		}
		printf("\r\n");
		update_boot_app();//app程序升级跳转
		usb_switch();//USB电子开关切换到amouse模式
    uart1_rx_process();//串口小工具查询设置SN和串口打印
	}
}
/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
* FileName    : uart1.c
* Description : 控制主机与MCU通信协议处理头文件
* Version     : v1.0
* Author      : taozhuo
* Date        : 20190718
* History     :
**************************************************************/
#ifndef _UART1_H_
#define _UART1_H_
#include "includes.h"

#define PRINT_BUF_LEN   512
#define INFO(...)		{if(g_param.print_level) print(__VA_ARGS__);}//带任务锁，不带条件的串口打印函数
#define printf(...)		{print(__VA_ARGS__);}//带任务锁，不带条件的串口打印函数



typedef struct
{
	u16 ready;
	u16 len;
	u8 rx[MAX_UART1_DMA_SIZE];
}uart1_dma_t;
extern uart1_dma_t g_uart1_dma;

/*函数声明*/
/*函数声明*/
void print(char *p_fmt,...);
void print_tx_complete(void);  // DMA发送完成回调
void uart1_func(void);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

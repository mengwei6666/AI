/***************************************************************
* FileName    : drv_uart.h
* Description : UART头文件
* Version     : V1.0
* Author      : taozhuo
* Date        : 
* History     :
**************************************************************/
#ifndef _DRV_UART_H_
#define _DRV_UART_H_
#include "includes.h"


#define MAX_UART1_DMA_SIZE	256		//串口接收深度
#define MAX_UART2_DMA_SIZE	256	//串口接收深度
/*函数声明*/
void drv_uart1_start(void);
void drv_uart1_close(void);
void drv_uart1_send_data(uint8_t data);

void drv_uart2_start(void);
void drv_uart2_close(void);
void drv_uart2_send_data(uint8_t data);

void drv_start(void);
void drv_close(void);
#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

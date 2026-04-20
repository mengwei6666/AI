/***************************************************************
* FileName    : drv_uart.c
* Description : UART驱动文件
* Version     : v1.0
* Author      : taozhuo
* Date        : 
* History     :
**************************************************************/
#include "includes.h"
/***************************************************************
* Name:   void drv_uart1_start(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 启动UART1
***************************************************************/
void drv_uart1_start(void)
{
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);//使能串口空闲中断
	HAL_UART_Receive_DMA(&huart1, (uint8_t *)g_uart1_dma.rx, MAX_UART1_DMA_SIZE);//使能串口DMA接收中断
}

/***************************************************************
* Name:   void drv_uart1_close(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 关闭UART1(注:关闭后不能通过drv_uart1_start启动)
***************************************************************/
void drv_uart1_close(void)
{
	/*禁能中断*/
	__HAL_UART_DISABLE_IT(&huart1, UART_IT_TXE);//禁止发送中断
	__HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);//禁止接收中断

	/*停止串口DMA*/
	HAL_UART_DMAStop(&huart1);

	/*禁能时钟*/
	__HAL_RCC_USART1_CLK_DISABLE();//USART1时钟
}

/***************************************************************
* Name:   void drv_uart1_send_data(uint8_t data)
* Input : data:待发送的一个字节
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: UART1发送一个字节
***************************************************************/
void drv_uart1_send_data(uint8_t data)
{
	HAL_UART_Transmit(&huart1, (uint8_t *)&data, 1, 0xFFFF);//发送一个字节
	/*等待发送结束*/
	while(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_TC)!=SET)//等待发送完成
	{}
}

/***************************************************************
* Name:   void drv_uart2_start(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 启动UART1
***************************************************************/
void drv_uart2_start(void)
{
	__HAL_UART_ENABLE_IT(&huart2, UART_IT_IDLE);//使能串口空闲中断
	HAL_UART_Receive_DMA(&huart2, (uint8_t *)g_uart2_dma.rx, MAX_UART2_DMA_SIZE);//使能串口DMA接收中断
}

/***************************************************************
* Name:   void drv_uart2_close(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 关闭UART1(注:关闭后不能通过drv_uart1_start启动)
***************************************************************/
void drv_uart2_close(void)
{
	/*禁能中断*/
	__HAL_UART_DISABLE_IT(&huart2, UART_IT_TXE);//禁止发送中断
	__HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);//禁止接收中断

	/*停止串口DMA*/
	HAL_UART_DMAStop(&huart2);

	/*禁能时钟*/
	__HAL_RCC_USART1_CLK_DISABLE();//USART1时钟
}

/***************************************************************
* Name:   void drv_uart2_send_data(uint8_t data)
* Input : data:待发送的一个字节
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: UART1发送一个字节
***************************************************************/
void drv_uart2_send_data(uint8_t data)
{
	HAL_UART_Transmit(&huart2, (uint8_t *)&data, 1, 0xFFFF);//发送一个字节
	/*等待发送结束*/
	while(__HAL_UART_GET_FLAG(&huart2,UART_FLAG_TC)!=SET)//等待发送完成
	{}
}


/***************************************************************
* Name:   void drv_close(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 启动相关的外设驱动
***************************************************************/
void drv_close(void)
{
	drv_uart1_close();//启动串口1
	drv_uart2_close();
	__enable_irq();//使能全局中断
}


/***************************************************************
* Name:   void drv_start(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 启动相关的外设驱动
***************************************************************/
void drv_start(void)
{
	drv_uart1_start();//启动串口1
	drv_uart2_start();//启动串口2
	__enable_irq();//使能全局中断
}




/*********************************************************************************
**                            End of File
*********************************************************************************/

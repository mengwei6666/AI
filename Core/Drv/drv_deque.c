/***************************************************************
* FileName    : drv_deque.c
* Description : 队列指针缓存区
* Version     : v1.0
* Author      : mw
* Date        : 
* History     :
**************************************************************/
#include "includes.h"


/***************************************************************
* Name:   void init_deque(deque_t *p_deque)
* Input : deque:双端队列指针
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description:  初始化一个双端队列
***************************************************************/
void init_deque(deque_t *p_deque)
{
	p_deque->head = p_deque->tail = p_deque->length = 0;
	p_deque->length = 0;
	for(uint8_t i = 0; i < QUEUELEN; i++)
	{
		p_deque->ad_tail_data[i].dir = 0;
		memset(p_deque->ad_tail_data[i].puls_buf,0,sizeof(p_deque->ad_tail_data[i].puls_buf));
	}
}

/***************************************************************
* Name:   uint8_t is_queue_full(deque_t *p_deque)
* Input : deque:双端队列指针
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 判断某个双端队列是否满
***************************************************************/
uint8_t is_queue_full(deque_t *p_deque)
{
	return p_deque->length >= QUEUELEN;
}

/***************************************************************
* Name:   uint8_t is_queue_empty(deque_t *p_deque)
* Input : deque:双端队列指针
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 判断某个双端队列是否为空
***************************************************************/
uint8_t is_queue_empty(deque_t *p_deque)
{
	return (p_deque->length == 0)?TRUE:FALSE;
}

/***************************************************************
* Name:   uint8_t queue_length(const deque_t *p_deque)
* Input : deque:双端队列指针 
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 判断某个双端队列有多少数据
***************************************************************/
uint8_t queue_length(const deque_t *p_deque)
{
	return (p_deque != NULL) ? p_deque->length : 0;
}


/***************************************************************
* Name:   uint8_t push_data(deque_t *p_deque, addata_t *p_data)
* Input : deque:双端队列指针 
					value:需要放入的数据
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 将一个数放入到双端队列
***************************************************************/
uint8_t push_data(deque_t *p_deque, addata_t *p_data)
{
	if (is_queue_full(p_deque))return FALSE;

	memcpy(&p_deque->ad_tail_data[p_deque->tail], p_data, sizeof(addata_t));
	// 循环更新尾指针
	p_deque->tail = (p_deque->tail + 1) % QUEUELEN;
	p_deque->length++;
	// printf("posh_length = %d \r\n", p_deque->length);
	return TRUE;
}
/***************************************************************
* Name:   uint8_t pop_data(deque_t *p_deque, addata_t *p_data)
* Input : deque:双端队列指针 
					data:需要弹出的数据
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 将双端队列的尾部数据弹出队列
***************************************************************/
uint8_t pop_data(deque_t *p_deque, addata_t *p_data)
{
	if (is_queue_empty(p_deque))return FALSE;
	
	memcpy(p_data, &p_deque->ad_tail_data[p_deque->head], sizeof(addata_t));
	
	// 更新队首指针和长度
	p_deque->head = (p_deque->head + 1) % QUEUELEN;
	p_deque->length--;
	// printf("pop_length = %d \r\n", p_deque->length);
	
	return TRUE;
}

/***************************************************************
* Name:  addata_t *pop_data_index(deque_t *p_deque)
* Input : deque:双端队列指针 
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 将双端队列的尾部数据弹出队列
***************************************************************/
addata_t *pop_data_index(deque_t *p_deque)
{
	if (is_queue_empty(p_deque))return FALSE;
	
	addata_t *p_data = &p_deque->ad_tail_data[p_deque->head];
	
	// 更新队首指针和长度
	p_deque->head = (p_deque->head + 1) % QUEUELEN;
	p_deque->length--;
	// printf("pop_length = %d \r\n", p_deque->length);
	
	return p_data;
}


/*********************************************************************************
**                            End of File
*********************************************************************************/

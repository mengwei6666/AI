/***************************************************************
* FileName    : drv_deque.h
* Description : 队列指针缓存区
* Version     : v1.0
* Author      : mw
* Date        : 
* History     :
**************************************************************/
#ifndef _DRV_DEQUE_H_
#define _DRV_DEQUE_H_
#include "includes.h"


#define QUEUELEN    14
#define PULSBUFLEN  1001

typedef struct
{
  uint8_t  dir;  //方向
  uint16_t puls_buf[PULSBUFLEN];  //480us的数据
}addata_t;

typedef struct 
{
  uint8_t head;
  uint8_t tail;
  uint8_t length;
  addata_t  ad_tail_data[QUEUELEN];
}deque_t;


void init_deque(deque_t *p_deque);
uint8_t is_queue_full(deque_t *p_deque);
uint8_t is_queue_empty(deque_t *p_deque);
uint8_t queue_length(const deque_t *p_deque);
uint8_t push_data(deque_t *p_deque, addata_t *p_data);
uint8_t pop_data(deque_t *p_deque, addata_t *p_data);

addata_t *pop_data_index(deque_t *p_deque);



#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

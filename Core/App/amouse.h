/***************************************************************
* FileName    : amouse.h
* Description : 控制主机与amouse处理功能
* Version     : v1.0
* Author      : mw
* Date        : 20251118
* History     :
**************************************************************/
#ifndef _AMOUSE_H_
#define _AMOUSE_H_
#include "includes.h"


void gear_ack(uint8_t slave, uint16_t num);
void uart2_rx_process(void);
void lcd_wake_up(void);
void uart2_tx_process(void);
void uart2_func(void);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

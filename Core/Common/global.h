/***************************************************************
* FileName    : global.h
* Description : 全局变量定义头文件
* Version     : v1.0
* Author      : taozhuo
* Date        : 
* History     :
**************************************************************/
#ifndef _GLOBAL_H_
#define _GLOBAL_H_
#include "includes.h"

typedef uint8_t		u8;
typedef int8_t		s8;
typedef uint16_t	u16;
typedef int16_t		s16;
typedef uint32_t	u32;
typedef int32_t		s32;
typedef uint64_t	u64;
typedef int64_t		s64;

#ifndef TRUE
	#define TRUE	1
#endif

#ifndef FALSE
	#define FALSE	0
#endif

#ifndef LOW
	#define LOW		0
#endif

#ifndef HIGH
	#define HIGH	1
#endif




/*函数声明*/
void HAL_IncTick(void);
void delay_us(u32 timeus);
void delay_ms(u32 timems);
void delay_ms_with_uart2(u32 timems);  //延时期间处理串口2数据
void sys_soft_reset(void);
uint8_t calc_time(u32* last_time, u32 interval);
u16 modbus_crc16(u8* p_buf, u16 len);
u32 hex_to_dec(u8 *p_hex, u32 ulen);
#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

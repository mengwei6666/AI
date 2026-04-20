/***************************************************************
* FileName    : global.c
* Description : 全局文件
* Version     : v1.0
* Author      : taozhuo
* Date        : 
* History     :
**************************************************************/
#include "includes.h"

/***************************************************************
* Name:   void HAL_IncTick(void)
* Input :void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 看门狗复位
***************************************************************/
void HAL_IncTick(void)
{
	uwTick += uwTickFreq;
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);  // PA0 喂狗
}

/***************************************************************
* Name:   void delay_us(u32 timeus)
* Input : timeus:延时时间us
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 延时函数，单位us(us级别的时间,NOP方式，72Mhz主频)
***************************************************************/
void delay_us(u32 timeus)
{
	u32 i = 0;

	for(i=0;i<timeus;i++)
	{
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
		__NOP(); __NOP();__NOP(); __NOP();
	}
}

/***************************************************************
* Name:   void delay_ms(u32 timems)
* Input : timems:延时时间ms
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 延时函数，单位ms
***************************************************************/
void delay_ms(u32 timems)
{
	HAL_Delay(timems);//使用sys_tick计时，1ms中断一次
}

/***************************************************************
* Name:   void delay_ms_with_uart2(u32 timems)
* Input : timems:延时时间ms
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description: 延时函数，单位ms，延时期间处理串口2数据
***************************************************************/
void delay_ms_with_uart2(u32 timems)
{
	u32 start_tick = HAL_GetTick();
	while((HAL_GetTick() - start_tick) < timems)
	{
		uart2_func(); //延时期间处理串口2数据
	}
}




/***************************************************************
* Name:   void sys_soft_reset(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 系统重启
***************************************************************/
void sys_soft_reset(void)
{
	NVIC_SystemReset();
	while(1);
}


/***************************************************************
* Name:   uint8_t calc_time(u32 *p_last_time, u32 interval)
* Input : ulOldTimems:当前时间,毫秒
* Output: void
* Return: 经过的时间间隔ms
* Author: taozhuo
* Revise: V1.0
* Description:计算指定时间到当前系统运行时间所经过的时间间隔,
							若指定时间与当前时间的间隔超过一个计时周期则可能会计算错误 ms
***************************************************************/
// 通用的时间检查函数，确保在指定的时间间隔后执行一次
uint8_t calc_time(u32 *p_last_time, u32 interval)
{
	if (HAL_GetTick() - *p_last_time > interval)
	{
		*p_last_time = HAL_GetTick();
		return true;
	}
	return false;
}

/***************************************************************
* Name:   u16 modbus_crc16(u8 *p_buf, u16 len)
* Input : p_ucBuf:待校准数据首地址 wLen:数据长度
* Output: void
* Return: 校验结果
* Author: taozhuo
* Revise: V1.0
* Description:对指定数据进行Modbus Crc16校验
***************************************************************/
u16 modbus_crc16(u8 *p_buf, u16 len)
{
	u32 i = 0;
	u32 cnt = 0;
	u16 tmp = 0xffff;//初始值

	/*按字节处理*/
	for(cnt=0; cnt<len; cnt++)
	{
		tmp = p_buf[cnt] ^ tmp;
		for(i=0; i<8; i++)//一个字节占8bit，按每bit处理
		{
			if(tmp & 0x01)
			{
				tmp = tmp >> 1;
				tmp = tmp ^ 0xA001;//多项式值
			}
			else
			{
				tmp = tmp >> 1;
			}
		}
	}
	return tmp;
}



/***************************************************************
* Name:   u32 hex_to_dec(u8 *p_hex, u32 ulen)
* Input : [p_hex:字符串指针,'\0'结尾] ulen:待转换的数据长度
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:16进制转10进制 :大端模式
***************************************************************/
u32 hex_to_dec(u8 *p_hex, u32 ulen)
{
	u32 i = 0;
	u32 result = 0;

	for(i=0; i<ulen; i++)
	{
		result += (u32)(p_hex[i])<<(8*(ulen-1-i));
	}

	return result;
}


/*********************************************************************************
**                            End of File
*********************************************************************************/

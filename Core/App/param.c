/***************************************************************
* FileName    : param.c
* Description : 控制主机与MCU通信协议处理
* Version     : V1.0
* Author      : mengwei
* Date        : 20250227
* History     :
**************************************************************/
#include "includes.h"




param_t	g_param;//终端参数(会存储)

/***************************************************************
* Name:   void param_read(param_t *p_param)
* Input : void
* Output: 读取的终端参数值
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:从指定地址的eeprom中加载存储的参数，防止出错，最多读取3次
***************************************************************/
void param_read(param_t *p_param)
{
	printf("param_read_sizeof=%d\r\n",sizeof(param_t));
	at24c512_read_buffer(AT24C512_ADDR, PARAM_SEVE_ADDR, sizeof(param_t), (u8 *)(p_param));
}

/***************************************************************
 * Name:	 void param_save(param_t *p_param)
 * Input : 终端参数结构体
 * Output: void
 * Return: void
 * Author: hwl
 * Revise: V1.0
 * Description: 保存终端参数到指定地址的eeprom中
 ***************************************************************/
void param_save(param_t *p_param)
{
	// printf("param_save_sizeof = %d\r\n",sizeof(param_t));
	at24c512_write_buffer(AT24C512_ADDR, PARAM_SEVE_ADDR, sizeof(param_t), (u8*)(p_param));
}


/***************************************************************
 * Name:	 void param_reset(param_t *p_param)
 * Input : p_TerParam:终端参数结构体指针
 * Output: void
 * Return: void
 * Author: hwl
 * Revise: V1.0
 * Description: 复位终端参数
 ***************************************************************/
void param_reset(param_t *p_param)
{
	memset(p_param, 0, sizeof(param_t));	// 清零所有参数

	p_param->flag = TER_PARAM_FLAG;	// 文件标识符
	sprintf((char*)p_param->soft_version,_CODE_VERSION_);//软件版本号
	sprintf((char*)p_param->terminal_sn, G_TERMINAL_SN);		//终端SN号
  p_param->print_level = 1; //默认串口打印等级1
	memset(&p_param->pos1, 0, sizeof(pos_param_t));
	memset(&p_param->pos2, 0, sizeof(pos_param_t));
	memset(&p_param->pos3, 0, sizeof(pos_param_t));
	memset(&p_param->home, 0, sizeof(pos_param_t));  // home初始化为0,0,0
	printf("<-- Reset terminal param. -->\r\n\r\n");
}






/***************************************************************
* Name:   void param_init(param_t *p_param)
* Input : void
* Output: p_param：读取的终端参数值
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:从指定地址的eeprom中加载存储的参数，防止出错，最多读取3次
***************************************************************/
void param_init(param_t *p_param)
{
	at24c512_init();							//eeprom初始化
	param_read(p_param);	//读取存储在flash中的参数值

	printf("p_param->flag = 0x%.X\r\n",p_param->flag);
	if (p_param->flag != TER_PARAM_FLAG)	//如果读取参数失败,则重新读取，最多读取3次
	{
		uint8_t i;
		for(i = 0; i < 3; i++)
		{
			at24c512_init();							//eeprom初始化
			delay_ms(100);
			param_read(p_param);	//读取存储在flash中的参数值
			if(p_param->flag == TER_PARAM_FLAG)//如果读取参数成功，则退出
			{
				break;
			}
		}
		if(i == 3)  //3次读取都失败时执行
		{
			param_reset(p_param);
			param_save(p_param);
		}
	}
	memcpy(&p_param->soft_version, _CODE_VERSION_, sizeof(_CODE_VERSION_));//参数值
}




/*****************************************************************************
**                            End of File
******************************************************************************/

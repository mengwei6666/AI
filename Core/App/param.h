/***************************************************************
* FileName    : param.c
* Description : 控制主机与MCU通信协议处理
* Version     : V1.0
* Author      : mengwei
* Date        : 20250227
* History     :
**************************************************************/
#ifndef _PARAM_H_
#define _PARAM_H_
#include "includes.h"

/*定义文件标识符*/
#define TER_PARAM_FLAG 			0x55AA //终端参数文件标识符
#define G_TERMINAL_SN				"1615760001"//字段1：项目代号(5-6字节) 字段2：软件版本号(4字节) 字段3：硬件版本号(4字节)
#define PARAM_SEVE_ADDR	    0x0000//参数存储地址


/*终端参数(会存储),注意需要4字节对齐*/
typedef struct
{
	uint16_t flag;								//值为0x55AA, 若不是则参数有问题, 用于Flash读出时检查
	uint16_t soft_version[30];		//软件版本号,占21个字节(字符串需要结束符) 保存到flash是双字保存的
	uint16_t terminal_sn[11];		//终端SN号,占10个字节(字符串需要结束符)  保存到flash是双字保存的
  uint16_t print_level;																							//串口打印等级
	pos_param_t pos1;				//位置1参数
	pos_param_t pos2;				//位置2参数
	pos_param_t pos3;				//位置3参数
	pos_param_t home;		
} param_t;
extern param_t	g_param;	//终端参数(会存储)

void param_init(param_t *p_param);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
* FileName    : drv_cvd5_hardlayer.c
* Description : cvd5驱动卡引脚配置硬件层
* Version     : V1.0
* Author      : mw
* Date        : 20251028
* History     :
**************************************************************/
#ifndef _DRV_CVD5_HARDLAYER_H_
#define _DRV_CVD5_HARDLAYER_H_
#include "includes.h"

#define  MOTOR_AXIS_NUMBER  3
#define  HIGH  1
#define  LOW   0

#define BIT01  0x0002
#define BIT02  0x0004
#define BIT03  0x0008
#define BIT04  0x0010
#define BIT05  0x0020
#define BIT06  0x0040
#define BIT07  0x0080
#define BIT08  0x0100
#define BIT09  0x0200
#define BIT10  0x0400
#define BIT11  0x0800
#define BIT12  0x1000
#define BIT13  0x2000
#define BIT14  0x4000
#define BIT15  0x8000


/*定义CVD5H的操作命令*/
#define CVD5H_WRITE_CMD      0x02//写命令
#define CVD5H_READ_CMD       0x03//读命令
#define CVD5H_ACTIVATE_CMD   0x08//从设置状态进入操作状态命令
#define CVD5H_DEACTIVATE_CMD 0x09//从操作状态进入设置状态命令
#define CVD5H_NOP_CMD        0x00//空操作命令

/*定义CVD5H的设值寄存器地址*/
#define CVD5H_NET_IN         0x02//指示灯、平滑、清报警、使能等设置
#define CVD5H_RUN_CRNT       0x04//运行电流百分比
#define CVD5H_STOP_CRNT      0x06//停机电流百分比
#define CVD5H_SETTING        0x0A//脉冲方式、操作源（IO/SPI）等设置
#define CVD5H_RESOLUTION     0x0C//细分设置
#define CVD5H_MOT_SEL        0x0E//电机型号选择




void init_spi_driver(void);
void motor_spi_init(uint8_t axis);

#endif
/*****************************************************************************
**                            End of File
******************************************************************************/
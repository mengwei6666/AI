/***************************************************************
* FileName    : includes.h
* Description : 主要的包含文件
* Version     : v1.0
* Author      : taozhuo
* Date        : 
* History     :
**************************************************************/
#ifndef __INCLUDES_H__
#define __INCLUDES_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdbool.h>
#include <math.h>
#include <stdint.h>

/*stm32库有文件*/
#include "stm32f4xx_hal.h"
#include "main.h"
#include "init.h"
#include "thread.h"

/*底层驱动头文件*/
#include "global.h"
#include "boot_info.h"

/*模块驱动头文件*/
#include "drv_uart.h"
#include "drv_cvd5_hardlayer.h"
#include "drv_gpio.h"
#include "drv_sht4x.h"
#include "drv_at24c512.h"
#include "drv_led.h"
#include "drv_key.h"

/*应用程序头文件"文件名"*/
#include "uart1.h"
#include "drv_deque.h"
#include "motor.h"
#include "fan.h"
#include "amouse.h"
#include "uart2.h"
#include "key.h"
#include "joystick.h"
#include "log.h"
#include "param.h"
#include "led.h"

#ifdef __cplusplus
}
#endif

#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
* FileName    : drv_gpio.c
* Description : UART驱动文件
* Version     : v1.0
* Author      : mw
* Date        : 
* History     :
**************************************************************/
#ifndef _DRV_GPIO_H_
#define _DRV_GPIO_H_
#include "includes.h"


typedef  struct
{
	GPIO_TypeDef* p_gpio_port;
	uint16_t      gpio_pin;
}gpio_para_def_t;


/* 电机换向 */
#define DIR_X(DIR)  HAL_GPIO_WritePin(DIR_X_GPIO_Port,DIR_X_Pin,DIR)  //1:向端点运行； 0向原点运行
#define DIR_Y(DIR)  HAL_GPIO_WritePin(DIR_Y_GPIO_Port,DIR_Y_Pin,DIR)  //1:向端点运行； 0向原点运行
#define DIR_Z(DIR)  HAL_GPIO_WritePin(DIR_Z_GPIO_Port,DIR_Z_Pin,DIR)  //1:向端点运行； 0向原点运行

/* 电机接近开关 */
#define CCWLS_X  HAL_GPIO_ReadPin(CCWLS_X_GPIO_Port,CCWLS_X_Pin) //端点开关
#define CWLS_X  HAL_GPIO_ReadPin(CWLS_X_GPIO_Port,CWLS_X_Pin) //原点开关
#define CCWLS_Y  HAL_GPIO_ReadPin(CCWLS_Y_GPIO_Port,CCWLS_Y_Pin) //端点开关
#define CWLS_Y  HAL_GPIO_ReadPin(CWLS_Y_GPIO_Port,CWLS_Y_Pin) //原点开关
#define CCWLS_Z  HAL_GPIO_ReadPin(CCWLS_Z_GPIO_Port,CCWLS_Z_Pin) //端点开关
#define CWLS_Z  HAL_GPIO_ReadPin(CWLS_Z_GPIO_Port,CWLS_Z_Pin) //原点开关



/* 编码器 */
#define ENCODE_A  HAL_GPIO_ReadPin(ENCODE_A_GPIO_Port,ENCODE_A_Pin) 
#define ENCODE_B  HAL_GPIO_ReadPin(ENCODE_B_GPIO_Port,ENCODE_B_Pin) 


/*AT24C512模拟I2C的IO定义*/
#define AT24C512_SCL_GPIO          GPIOB,GPIO_PIN_6
#define AT24C512_SCL_H             HAL_GPIO_WritePin(AT24C512_SCL_GPIO, GPIO_PIN_SET)
#define AT24C512_SCL_L             HAL_GPIO_WritePin(AT24C512_SCL_GPIO, GPIO_PIN_RESET)
#define AT24C512_SCL_READ          HAL_GPIO_ReadPin(AT24C512_SCL_GPIO)

#define AT24C512_SDA_GPIO          GPIOB,GPIO_PIN_7
#define AT24C512_SDA_H             HAL_GPIO_WritePin(AT24C512_SDA_GPIO, GPIO_PIN_SET)
#define AT24C512_SDA_L             HAL_GPIO_WritePin(AT24C512_SDA_GPIO, GPIO_PIN_RESET)
#define AT24C512_SDA_READ          HAL_GPIO_ReadPin(AT24C512_SDA_GPIO)

 

#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

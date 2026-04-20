/***************************************************************
* FileName    : drv_cvd5_hardlayer.c
* Description : cvd5驱动卡引脚配置硬件层(CVD5V-KS)
* Version     : V1.0
* Author      : mw
* Date        : 20251028
* History     :
**************************************************************/
#include "includes.h"


gpio_para_def_t  g_spi_enable[MOTOR_AXIS_NUMBER] =
{
	{ENA_X_GPIO_Port,ENA_X_Pin},
	{ENA_Y_GPIO_Port,ENA_Y_Pin},
	{ENA_Z_GPIO_Port,ENA_Z_Pin},
};

gpio_para_def_t  g_spi_rst[MOTOR_AXIS_NUMBER] =
{
	{RST_X_GPIO_Port,RST_X_Pin},
	{RST_Y_GPIO_Port,RST_Y_Pin},
	{RST_Z_GPIO_Port,RST_Z_Pin},
};

gpio_para_def_t  g_spi_oe[MOTOR_AXIS_NUMBER] =
{
	{SPI_X_OE_GPIO_Port,SPI_X_OE_Pin},
	{SPI_Y_OE_GPIO_Port,SPI_Y_OE_Pin},
	{SPI_Z_OE_GPIO_Port,SPI_Z_OE_Pin},
};

gpio_para_def_t  g_spi_cs[MOTOR_AXIS_NUMBER] =
{
	{SPI_X_NSS_GPIO_Port,SPI_X_NSS_Pin},
	{SPI_Y_NSS_GPIO_Port,SPI_Y_NSS_Pin},
	{SPI_Z_NSS_GPIO_Port,SPI_Z_NSS_Pin},
};

gpio_para_def_t  g_spi_sck[MOTOR_AXIS_NUMBER] =
{
	{SPI_X_SCK_GPIO_Port,SPI_X_SCK_Pin},
	{SPI_Y_SCK_GPIO_Port,SPI_Y_SCK_Pin},
	{SPI_Z_SCK_GPIO_Port,SPI_Z_SCK_Pin},
};

gpio_para_def_t  g_spi_miso[MOTOR_AXIS_NUMBER] =
{
	{SPI_X_MISO_GPIO_Port,SPI_X_MISO_Pin},
	{SPI_Y_MISO_GPIO_Port,SPI_Y_MISO_Pin},
	{SPI_Z_MISO_GPIO_Port,SPI_Z_MISO_Pin},
};

gpio_para_def_t  g_spi_mosi[MOTOR_AXIS_NUMBER] =
{
	{SPI_X_MOSI_GPIO_Port,SPI_X_MOSI_Pin},
	{SPI_Y_MOSI_GPIO_Port,SPI_Y_MOSI_Pin},
	{SPI_Z_MOSI_GPIO_Port,SPI_Z_MOSI_Pin},
};





/***************************************************************
* Name:   void cvd5h_motor_enable_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路电机ID号)；  level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:电机使能控制
***************************************************************/
void cvd5h_motor_enable_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_enable[channel].p_gpio_port, g_spi_enable[channel].gpio_pin, level);
}

/***************************************************************
* Name:   void cvd5h_motor_rst_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路电机ID号)；  level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:电机复位控制
***************************************************************/
void cvd5h_motor_rst_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_rst[channel].p_gpio_port,g_spi_rst[channel].gpio_pin,level);
}

/***************************************************************
* Name:   void cvd5h_motor_oe_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路电机ID号)；  level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:电平转换芯片OE引脚控制（高电平有效）
***************************************************************/
void cvd5h_motor_oe_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_oe[channel].p_gpio_port,g_spi_oe[channel].gpio_pin,level);
}
/***************************************************************
* Name:   void cvd5h_motor_cs_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:驱动卡的CS脚控制，低电平有效(模拟SPI)
***************************************************************/
void cvd5h_motor_cs_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_cs[channel].p_gpio_port,g_spi_cs[channel].gpio_pin,level);
}
/***************************************************************
* Name:   void cvd5h_motor_sck_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:SCK脚控制(模拟SPI)
***************************************************************/
void cvd5h_motor_sck_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_sck[channel].p_gpio_port,g_spi_sck[channel].gpio_pin,level);
}
/***************************************************************
* Name:   void cvd5h_motor_mosi_ctrl(uint8_t channel,uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:MOSI脚控制(模拟SPI)
***************************************************************/
void cvd5h_motor_mosi_ctrl(uint8_t channel,uint8_t level)
{
	HAL_GPIO_WritePin(g_spi_mosi[channel].p_gpio_port,g_spi_mosi[channel].gpio_pin,level);
}
/***************************************************************
* Name:   uint8_t cvd5h_motor_miso_read(uint8_t channel)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:MISO脚读取(模拟SPI)
***************************************************************/
uint8_t cvd5h_motor_miso_read(uint8_t channel)
{
	return HAL_GPIO_ReadPin(g_spi_miso[channel].p_gpio_port,g_spi_miso[channel].gpio_pin);
}


/***************************************************************
* Name:   void cvd5h_motor_all_cs_disable(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:电机CS所有失能
***************************************************************/
void cvd5h_motor_all_cs_disable(void)
{
	uint8_t i;
	for(i = 0;i< MOTOR_AXIS_NUMBER;i++)
	{
		cvd5h_motor_cs_ctrl(i,HIGH);
	}
}

/***************************************************************
* Name:   static void cvd5h_oe_ctrl(uint8_t channel, uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:电平转换芯片OE引脚控制（高电平有效）
***************************************************************/
static void cvd5h_oe_ctrl(uint8_t channel, uint8_t level)
{
	cvd5h_motor_oe_ctrl(channel,level);
}



/***************************************************************
* Name:   static void cvd5h_cs_ctrl(uint8_t channel, uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H驱动卡的CS脚控制，低电平有效(模拟SPI)
***************************************************************/
static void cvd5h_cs_ctrl(uint8_t channel, uint8_t level)
{
	cvd5h_motor_all_cs_disable();
	if(level == LOW)
	{
		cvd5h_motor_cs_ctrl(channel,level);
	}
}

/***************************************************************
* Name:   static void cvd5h_sck_ctrl(uint8_t channel, uint8_t level)
* Input : channel:通道号(多路SPI) level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H驱动卡的SCK脚控制(模拟SPI)
***************************************************************/
static void cvd5h_sck_ctrl(uint8_t channel, uint8_t level)
{
	cvd5h_motor_sck_ctrl(channel,level);
}

/***************************************************************
* Name:   static void cvd5h_mosi_ctrl(uint8_t channel, uint8_t level)
* Input : channel:通道号(多路SPI) ucLevel:0-低电平 1-高电平
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H驱动卡的MOSI脚控制(模拟SPI)
***************************************************************/
static void cvd5h_mosi_ctrl(uint8_t channel, uint8_t level)
{
	cvd5h_motor_mosi_ctrl(channel,level);
}

/***************************************************************
* Name:   static uint8_t cvd5h_miso_read(uint8_t channel)
* Input : channel:通道号(多路SPI)
* Output: void
* Return: 返回读取的电平值
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H驱动卡的MISO脚读取(模拟SPI)
***************************************************************/
static uint8_t cvd5h_miso_read(uint8_t channel)
{
	return cvd5h_motor_miso_read(channel);
}

/***************************************************************
* Name:   static void cvd5h_spi_rw(uint8_t channel, uint8_t *p_tx, uint8_t *p_rx, uint8_t len)
* Input : channel:通道号(多路SPI) p_tx:写入数据的指针 len:待读写的数据长度
* Output: p_rx:读取的数据指针
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:通过模拟SPI读写多个字节(先写p_tx,然后读数据到p_rx)
***************************************************************/
static void cvd5h_spi_rw(uint8_t channel, uint8_t *p_tx, uint8_t *p_rx, uint8_t len)
{
	uint8_t i=0,j=0;

	cvd5h_oe_ctrl(channel, HIGH);//使能电平转换芯片
	delay_ms(3);//延时一下，最小帧间隔1ms

	cvd5h_cs_ctrl(channel, LOW);
	delay_us(3);//等待至少90ns

	for(i=0;i<len;i++)
	{
		/*CVD5H在SCK上升沿采样*/
		for(j=0;j<8;j++)
		{
			cvd5h_sck_ctrl(channel, LOW);
			if(p_tx[i]&0x80) cvd5h_mosi_ctrl(channel, HIGH);
			else             cvd5h_mosi_ctrl(channel, LOW);
			p_tx[i] = p_tx[i]<<1;
			delay_us(1);//延时一下

			cvd5h_sck_ctrl(channel, HIGH);
			delay_us(1);//延时一下

			p_rx[i] = p_rx[i]<<1;
			if(cvd5h_miso_read(channel)) p_rx[i]++;
			delay_us(1);//延时一下
		}
	}
	delay_us(3);//等待至少90ns
	cvd5h_cs_ctrl(channel, HIGH);
}

/***************************************************************
* Name:   uint32_t cvd5h_write_reg(uint8_t channel, uint8_t reg_addr, uint16_t data)
* Input : channel:通道号(多路SPI) reg_addr:寄存器地址 data:待写入数据
* Output: void
* Return: 返回STATUS
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI向指定寄存器写入一个半字（0x02:write command）
***************************************************************/
uint32_t cvd5h_write_reg(uint8_t channel, uint8_t reg_addr, uint16_t data)
{
	uint8_t tx[6] = {0};
	uint8_t rx[6] = {0};

	/*数据打包*/
	tx[0] = CVD5H_WRITE_CMD;   //写命令
	tx[1] = reg_addr;          //寄存器地址
	tx[2] = 0x00;              //预留2字节
	tx[3] = 0x00;
	tx[4] = (uint8_t)(data>>8);//写入一个半字
	tx[5] = (uint8_t)data;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 6);

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);
}

/***************************************************************
* Name:   uint32_t cvd5h_read_reg(uint8_t channel, uint8_t reg_addr, uint16_t *p_data)
* Input : channel:通道号(多路SPI) reg_addr:寄存器地址
* Output: p_data:读取到的一个半字
* Return: 返回STATUS
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI向指定寄存器读取一个半字（0x03:read command）
***************************************************************/
uint32_t cvd5h_read_reg(uint8_t channel, uint8_t reg_addr, uint16_t *p_data)
{
	uint8_t tx[6] = {0};
	uint8_t rx[6] = {0};

	/*数据打包*/
	tx[0] = CVD5H_READ_CMD;//读命令
	tx[1] = reg_addr;      //寄存器地址
	tx[2] = 0x00;          //预留2字节
	tx[3] = 0x00;
	tx[4] = 0x00;          //默认写0
	tx[5] = 0x00;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 6);

	/*更新读取的数据*/
	*p_data = ((uint16_t)rx[4]<<8)|rx[5];

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);
}

/***************************************************************
* Name:   uint32_t cvd5h_read_multiple_reg(uint8_t channel, uint8_t reg_addr, uint16_t *p_data)
* Input : channel:通道号(多路SPI) reg_addr:寄存器地址
* Output: p_data:读取到的一个半字
* Return: 返回STATUS
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI向指定寄存器读取一个半字（0x03:read command）
***************************************************************/
uint32_t cvd5h_read_multiple_reg(uint8_t channel, uint8_t reg_addr, uint16_t *p_data)
{
	uint8_t tx[6] = {0};
	uint8_t rx[6] = {0};

	/*数据打包*/
	tx[0] = CVD5H_READ_CMD;//读命令
	tx[1] = reg_addr;      //寄存器地址
	tx[2] = 0x00;          //预留2字节
	tx[3] = 0x00;
	tx[4] = 0x00;          //默认写0
	tx[5] = 0x00;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 6);

	/*更新读取的数据*/
	*p_data = ((uint16_t)rx[4]<<8)|rx[5];

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);
}

/***************************************************************
* Name:   uint32_t cvd5h_deactivate_cmd(uint8_t channel)
* Input : channel:通道号(多路SPI)
* Output: void
* Return: 返回STATUS
* Author: mw
* Revise: V1.0
* Description:CVD5H通过SPI下发deactivate命令，从操作状态进入设置状态（0x09:deactivate command）
*             上电或复位后进入设置状态，发送activate后，进入操作状态；
*             若要返回设置状态，在操作状态下发送deactivate指令即可。
***************************************************************/
uint32_t cvd5h_deactivate_cmd(uint8_t channel)
{
	uint8_t tx[4] = {0};
	uint8_t rx[4] = {0};

	/*数据打包*/
	tx[0] = CVD5H_DEACTIVATE_CMD;//deactivate命令
	tx[1] = 0x00;
	tx[2] = 0x00;//预留2字节
	tx[3] = 0x00;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 4);

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);

}


/***************************************************************
* Name:   void cvd5h_motor_select_source(uint8_t channel, uint8_t source)
* Input : channel:通道号(多路SPI) source:0-IO控制 1-SPI控制（默认0）
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:CVD5H通过SPI设置电机型号选择方式IO配置或者SPI配置。
*             注：SETTING寄存器说明如下：
*             bit3:STOP-CRNT-RELATE  停机电流百分比的参考。0-额定电流 1-运行电流（默认0）
*             bit6:1P/2P             脉冲模式选择。0-单脉冲 1-双脉冲（默认0）
*             bit9:ENABLE-SRC        电机激励控制源。0-IO控制 1-SPI控制（默认0）
*             bit10:MOT-SEL-SRC      选择电机型号配置方式。0-通过IO配置 1-通过SPI配置（默认0）
*             bit11:STOP-CRNT-SRC    停机电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit12:RUN-CRNT-SRC     运行电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit13:SD-EN-SRC        电源平滑使能控制源。0-IO控制 1-SPI控制（默认1）
*             bit14:1P/2P-SRC        脉冲输入模式设置源。0-禁止 1-SPI控制（默认1）
***************************************************************/
void cvd5h_motor_select_source(uint8_t channel, uint8_t source)
{
	uint16_t reg_data = 0;

	/*先读取当前寄存器的值*/
	cvd5h_read_multiple_reg(channel, CVD5H_SETTING, &reg_data);

	/*设置MOT-SEL-SRC值（bit10）*/
	if(source) reg_data |= BIT10;
	else       reg_data &= (~BIT10);

	/*写回SETTING寄存器*/
	cvd5h_write_reg(channel, CVD5H_SETTING, reg_data);
}



/***************************************************************
* Name:   void cvd5h_motor_select(uint8_t channel, uint16_t select)
* Input : channel:通道号(多路SPI) select:电机型号选择
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI选择电机型号。
*             注：MOT-SEL寄存器说明如下（默认0xFF00）：
*             set     5相型号(A/相)
*             0xFF00  PK513/PK52*(0.35A/相)
*             0xFE01  PK52*H/PK54*(0.75A/相)
*             0xFD02  PKP52*(1.2A/相)
*             0xFC03  PK56*(1.4A/相)
*             0xFB04  PKP54*(1.8A/相)
*             0xFA05  PKP56*FN24/PKP56*FMN(2.4A/相)
***************************************************************/
void cvd5h_motor_select(uint8_t channel, uint16_t select)
{
	/*写MOT-SEL寄存器*/
	cvd5h_write_reg(channel, CVD5H_MOT_SEL, select);
}


/***************************************************************
* Name:   void cvd5h_set_resolution(uint8_t channel, uint16_t resolution)
* Input : channel:通道号(多路SPI) resolution:设置的细分微步（P/R即步/圈）
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置电机的细分微步。
*             注：RESOLUTION寄存器说明如下（默认10）：
*             set   P/R     高分辨率P/R  细分数
*             4     200     400        2相电机满步
*             8     400     800        2相电机半步
*             10    500     1000       5相电机满步
*             16    800     1600       2相电机4细分
*             20    1000    2000       5相电机半步
*             25    1250    2500       5相电机2.5细分
*             32    1600    3200       2相电机8细分
*             40    2000    4000       5相电机4细分
*             50    2500    5000       5相电机5细分
*             64    3200    6400       2相电机16细分
*             80    4000    8000       5相电机8细分
*             100   5000    10000      5相电机10细分
*             128   6400    12800      2相电机32细分
*             200   10000   20000      5相电机20细分
*             250   12500   25000      5相电机25细分
*             256   12800   25600      2相电机64细分
*             400   20000   40000      5相电机40细分
*             500   25000   50000      5相电机50细分
*             512   25600   51200      2相电机128细分
*             800   40000   80000      5相电机80细分
*             1000  50000   100000     5相电机100细分
*             1024  51200   102400     2相电机256细分
*             1250  62500   125000     5相电机125细分
*             2000  100000  200000     5相电机200细分
*             2500  125000  250000     5相电机250细分
***************************************************************/
void cvd5h_set_resolution(uint8_t channel, uint16_t resolution)
{
	/*写RESOLUTION寄存器*/
	cvd5h_write_reg(channel, CVD5H_RESOLUTION, resolution);
}


/***************************************************************
* Name:   void cvd5h_set_run_current(uint8_t channel, uint16_t current)
* Input : channel:通道号(多路SPI) current:运行电流百分比（扩大10倍，0-1000）
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置运行电流百分比
***************************************************************/
void cvd5h_set_run_current(uint8_t channel, uint16_t current)
{
	/*限幅判断，最大100.0%*/
	if(current > 1000) current = 1000;

	/*写回RUN_CRNT寄存器*/
	cvd5h_write_reg(channel, CVD5H_RUN_CRNT, current);
}


/***************************************************************
* Name:   void cvd5h_stop_current_relate(uint8_t channel, uint8_t source)
* Input : channel:通道号(多路SPI) source:停机电流百分比的参考。0-额定电流 1-运行电流（默认0）
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置停机电流百分比的参考（额定电流或者运行电流）
*             注：SETTING寄存器说明如下：
*             bit3:STOP-CRNT-RELATE  停机电流百分比的参考。0-额定电流 1-运行电流（默认0）
*             bit6:1P/2P             脉冲模式选择。0-单脉冲 1-双脉冲（默认0）
*             bit9:ENABLE-SRC        电机激励控制源。0-IO控制 1-SPI控制（默认0）
*             bit10:MOT-SEL-SRC      选择电机参数配置方式。0-通过IO配置 1-通过SPI配置（默认0）
*             bit11:STOP-CRNT-SRC    停机电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit12:RUN-CRNT-SRC     运行电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit13:SD-EN-SRC        电源平滑使能控制源。0-IO控制 1-SPI控制（默认1）
*             bit14:1P/2P-SRC        脉冲输入模式设置源。0-禁止 1-SPI控制（默认1）
***************************************************************/
void cvd5h_stop_current_relate(uint8_t channel, uint8_t source)
{
	uint16_t reg_data = 0;

	/*先读取当前寄存器的值*/
	cvd5h_read_multiple_reg(channel, CVD5H_SETTING, &reg_data);

	/*设置STOP-CRNT-RELATE值（bit3）*/
	if(source) reg_data |= BIT03;
	else       reg_data &= (~BIT03);

	/*写回SETTING寄存器*/
	cvd5h_write_reg(channel, CVD5H_SETTING, reg_data);
}

/***************************************************************
* Name:   void cvd5h_smooth_enable_source(uint8_t channel, uint8_t source)
* Input : channel:通道号(多路SPI) source:0-IO控制 1-SPI控制（默认1）
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置运行电源的控制源。
*             注：SETTING寄存器说明如下：
*             bit3:STOP-CRNT-RELATE  停机电流百分比的参考。0-额定电流 1-运行电流（默认0）
*             bit6:1P/2P             脉冲模式选择。0-单脉冲 1-双脉冲（默认0）
*             bit9:ENABLE-SRC        电机激励控制源。0-IO控制 1-SPI控制（默认0）
*             bit10:MOT-SEL-SRC      选择电机型号配置方式。0-通过IO配置 1-通过SPI配置（默认0）
*             bit11:STOP-CRNT-SRC    停机电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit12:RUN-CRNT-SRC     运行电流控制源。0-IO控制 1-SPI控制（默认1）
*             bit13:SD-EN-SRC        电源平滑使能控制源。0-IO控制 1-SPI控制（默认1）
*             bit14:1P/2P-SRC        脉冲输入模式设置源。0-禁止 1-SPI控制（默认1）
***************************************************************/
void cvd5h_smooth_enable_source(uint8_t channel, uint8_t source)
{
	uint16_t reg_data = 0;

	/*先读取当前寄存器的值*/
	cvd5h_read_multiple_reg(channel, CVD5H_SETTING, &reg_data);

	/*设置SD-EN-SRC值（bit13）*/
	if(source) reg_data |= BIT13;
	else       reg_data &= (~BIT13);

	/*写回SETTING寄存器*/
	cvd5h_write_reg(channel, CVD5H_SETTING, reg_data);
}


/***************************************************************
* Name:   cvd5h_filter_enable()
* Input : channel:通道号(多路SPI) enable:0-失能 1-使能
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置命令过滤功能
*             注：NET_IN寄存器说明如下：
*             bit1:ENABLE        电机使能。0-禁能 1-使能（默认0）
*             bit2:ALM-RST       报警清除。0-无操作 1-清除报警（默认0）
*             bit3:ERR-CLR       通讯错误清除。0-无操作 1-清除通讯错误（默认0）
*             bit8:SD-EN         驱动平滑。0-失能 1-使能（默认1）
*             bit9:FIL_EN        命令过滤。0-失能 1-使能（默认0）
*             bit14:PWR-LED-DIS  电源指示灯。0-启用 1-禁用（默认0）
*             bit15:ALM-LED-DIS  报警指示灯。0-启用 1-禁用（默认0）
***************************************************************/
void cvd5h_filter_enable(uint8_t channel, uint8_t enable)
{
	uint16_t reg_data = 0;

	/*先读取当前寄存器的值*/
	cvd5h_read_reg(channel, CVD5H_NET_IN, &reg_data);

	/*设置FIL-EN值（bit9）*/
	if(enable) reg_data |= BIT09;
	else       reg_data &= (~BIT09);

	/*写回NET_IN寄存器*/
	cvd5h_write_reg(channel, CVD5H_NET_IN, reg_data);
}

/***************************************************************
* Name:   void cvd5h_smooth_enable(uint8_t channel, uint8_t enable)
* Input : channel:通道号(多路SPI) enable:0-失能 1-使能
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置驱动平滑功能
*             注：NET_IN寄存器说明如下：
*             bit1:ENABLE        电机使能。0-禁能 1-使能（默认0）
*             bit2:ALM-RST       报警清除。0-无操作 1-清除报警（默认0）
*             bit3:ERR-CLR       通讯错误清除。0-无操作 1-清除通讯错误（默认0）
*             bit8:SD-EN         驱动平滑。0-失能 1-使能（默认1）
*             bit9:FIL_EN        命令过滤。0-失能 1-使能（默认0）
*             bit14:PWR-LED-DIS  电源指示灯。0-启用 1-禁用（默认0）
*             bit15:ALM-LED-DIS  报警指示灯。0-启用 1-禁用（默认0）
***************************************************************/
void cvd5h_smooth_enable(uint8_t channel, uint8_t enable)
{
	uint16_t reg_data = 0;

	/*先读取当前寄存器的值*/
	cvd5h_read_reg(channel, CVD5H_NET_IN, &reg_data);

	/*设置SD-EN值（bit8）*/
	if(enable) reg_data |= BIT08;
	else       reg_data &= (~BIT08);

	/*写回NET_IN寄存器*/
	cvd5h_write_reg(channel, CVD5H_NET_IN, reg_data);
}
/***************************************************************
* Name:   void cvd5h_set_stop_current(uint8_t channel, uint16_t current)
* Input : channel:通道号(多路SPI) current:停机电流百分比（扩大10倍，0-1000）
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI设置停机电流百分比
*             注：手册推荐停机电流不要超过50.0%
***************************************************************/
void cvd5h_set_stop_current(uint8_t channel, uint16_t current)
{
	/*限幅判断，最大100.0%*/
	if(current > 1000) current = 1000;

	/*写回STOP_CRNT寄存器*/
	cvd5h_write_reg(channel, CVD5H_STOP_CRNT, current);
}

/***************************************************************
* Name:   uint32_t cvd5h_activate_cmd(uint8_t channel)
* Input : channel:通道号(多路SPI)
* Output: void
* Return: 返回STATUS
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI下发activate命令，从设置状态进入操作状态（0x08:activate command）
*             上电或复位后进入设置状态，发送activate后，进入操作状态；
*             若要返回设置状态，在操作状态下发送deactivate指令即可。
***************************************************************/
uint32_t cvd5h_activate_cmd(uint8_t channel)
{
	uint8_t tx[4] = {0};
	uint8_t rx[4] = {0};

	/*数据打包*/
	tx[0] = CVD5H_ACTIVATE_CMD;//activate命令
	tx[1] = 0x00;
	tx[2] = 0x00;//预留2字节
	tx[3] = 0x00;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 4);

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);
}

/***************************************************************
* Name:   uint32_t cvd5h_nop_cmd(uint8_t channel)
* Input : channel:通道号(多路SPI)
* Output: void
* Return: 返回STATUS
* Author: taozhuo
* Revise: V1.0
* Description:CVD5H通过SPI下发nop命令（0x00:no operation command）
***************************************************************/
uint32_t cvd5h_nop_cmd(uint8_t channel)
{
	uint8_t tx[4] = {0};
	uint8_t rx[4] = {0};

	/*数据打包*/
	tx[0] = CVD5H_NOP_CMD;//nop命令
	tx[1] = 0x00;
	tx[2] = 0x00;//预留2字节
	tx[3] = 0x00;

	/*写入数据*/
	cvd5h_spi_rw(channel, tx, rx, 4);

	/*返回STATUS[0]和STATUS[0]*/
	return (((uint32_t)rx[0]<<24)|((uint32_t)rx[1]<<16)|((uint32_t)rx[2]<<8)|rx[3]);
}



/***************************************************************
* Name:   void motor_spi_init(uint8_t axis)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:设置spi电机驱动期的基本值
***************************************************************/
void motor_spi_init(uint8_t axis)
{
	cvd5h_motor_enable_ctrl(axis,DRV_DISABLE); //电机使能控制
	cvd5h_motor_rst_ctrl(axis,DRV_ENALBE); //电机复位控制
	delay_ms_with_uart2(100);
	cvd5h_motor_rst_ctrl(axis,DRV_DISABLE); //电机复位控制
	delay_ms_with_uart2(600);
	cvd5h_deactivate_cmd(axis); //从操作状态进入设置状态
	delay_ms_with_uart2(60);
	cvd5h_motor_select_source(axis,1);  //选择spi配置
	cvd5h_motor_select(axis,0xFD02); //CVD5H通过SPI选择电机型号 0xFE01:PK52*H/PK54*(0.75A/相)
	cvd5h_set_resolution(axis,MOTOR_STEP * MOTOR_SCL); //设置电机的细分微步 5相电机没有细分 细分数乘细分倍率
	cvd5h_smooth_enable_source(axis,1);//设置运行电源的控制源
	cvd5h_smooth_enable(axis,1); //CVD5H通过SPI设置驱动平滑功能
	cvd5h_filter_enable(axis,1); //命令过滤使能
	cvd5h_stop_current_relate(axis,1);//设置停机电流百分比的参考
	cvd5h_set_run_current(axis,850); //设置运行电流百分比
	cvd5h_set_stop_current(axis,400); //设置停机电流百分比
	cvd5h_activate_cmd(axis); //从设置状态进入操作状态
	delay_ms_with_uart2(60);
	if((cvd5h_nop_cmd(axis)&BIT15) != 0) //下发nop命令
	{
		delay_ms_with_uart2(10);
		cvd5h_motor_enable_ctrl(axis,DRV_ENALBE); //电机使能控制
	}
}

/*****************************************************************************
**                            End of File
******************************************************************************/
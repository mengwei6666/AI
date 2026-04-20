/***************************************************************
* FileName    : uart2.c
* Description : 控制amouse与MCU通过uart2通信协议处理
* Version     : V1.0
* Author      : mw
* Date        : 20251118
* History     :
**************************************************************/
#ifndef _UART2_H_
#define _UART2_H_
#include "includes.h"



/* 屏幕唤醒 最大延时时间 */
#define LCD_WAKE_UP_TIME  9  // 单位秒

/* 使能 */
#define ENABLE 1
#define DISENABLE 0

/* 功能码 */
#define CMDR_REGS  0x03 //读多个寄存器
#define CMDW_REG   0x05 //写单个寄存器
#define CMDW_REGS  0x10 //写多个寄存器

/* 从机地址 */
#define SLA_LCD 0x0E     //LCD显示板
#define SLA_MAIN 0x12    //主控板

/* 寄存器数量 */
#define REG_NUM			30

/* 寄存器地址 */
#define REG_VERSION							0x0000			//版本号
#define REG_PRINTF							0x0020			//调试信息
#define REG_USB_SWITCH_CTRL			0x006D			//USB电子开关控制寄存器
#define REG_Y_OFF								0x0244			//Y轴禁止
#define REG_Z_LIMIT							0x0245			//Z轴限制
#define REG_COARSE_WORK					0x0267			//粗调工作范围
#define REG_FINE_WORK						0x0268			//细调工作范围
#define REG_XFINE_WORK					0x0269			//精调工作范围
#define REG_RETURN_SPEED				0x026C			//归零速度
#define REG_LEFT_RIGHT					0x0273			//左右手
#define REG_PAGE								0x0274			//页面
#define REG_GEAR								0x0275			//档位切换
#define REG_POS_CTRL_TARGET			0x0276			//需要移动到的POS点
#define REG_POS_CTRL_STATUS			0x0277			//POS位状态
#define REG_X_POS								0x0278			//x坐标
#define REG_Y_POS								0x027A			//y坐标
#define REG_Z_POS								0x027C			//Z坐标
#define REG_UPPER_LIMIT					0x027E			//上限位
#define REG_LOW_LIMIT						0x027F			//下限位
#define REG_LEFT_LIMIT					0x0280			//左限位
#define REG_RIGHT_LIMIT					0x0281			//右限位
#define REG_COARSE_SPEED				0x0282			//粗调弹性速度设置
#define REG_FINE_SPEED					0x0283			//细调弹性速度设置
#define REG_XFINE_SPEED					0x0284			//精调弹性速度设置
#define REG_COARSE_Z_SPEED			0x0285			//粗调Z慢动速度设置
#define REG_FINE_Z_SPEED				0x0286			//细调Z慢动速度设置
#define REG_XFINE_Z_SPEED				0x0287			//精调Z慢动速度设置
#define REG_UI_WAKE_UP					0x06F2			//LCD屏休眠唤醒


/* USB 电子开关通道控制 */
#define USB_CHANNEL_0           0x00  // 通道0
#define USB_CHANNEL_1           0x01  // 通道1

/* 需要移动到的POS点 */
#define POS_TARGET_NONE         0x00  // 无动作
#define POS_TARGET_1            0x01  // 移动到POS1
#define POS_TARGET_2            0x02  // 移动到POS2
#define POS_TARGET_3            0x03  // 移动到POS3

/* POS状态 */
#define POS_STATE_OFF_POS       0x00  // 不在位
#define POS_STATE_MOVING        0x01  // 运动中
#define POS_STATE_ON_POS        0x02  // 在位

void vbus_enable_ctrl(uint8_t level);
void signal_enable_ctrl(uint8_t level);
void amouse_upload(void);
void amouse_init(void);


typedef struct
{
	uint8_t flags; //是否收到数据标志位
	uint16_t len; //接收数据长度
	uint8_t  addr; //从机地址
	uint8_t  cmd; //功能码
	uint16_t reg; //寄存器
	uint16_t reg_num; //寄存器个数
	uint16_t reg_data[REG_NUM]; // 寄存器数据
	uint8_t rx[MAX_UART2_DMA_SIZE]; // DMA接收缓冲区
  uint8_t tx[MAX_UART2_DMA_SIZE]; // DMA发送缓冲区
  volatile uint8_t tx_busy;        // 发送忙标志
} uart2_dma_t;
extern volatile uart2_dma_t g_uart2_dma;

/*函数声明*/
void uart2_tx_complete(void);
void uart2_send(uint8_t *buf, uint8_t len);
void read_regs(uint8_t slave, uint16_t addr, uint16_t num);
void write_reg(uint8_t slave, uint16_t addr, uint16_t value);
void write_regs(uint8_t slave, uint16_t addr, uint16_t num, uint16_t *values);
void read_regs_ack(uint8_t slave, uint16_t num, uint16_t *values);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

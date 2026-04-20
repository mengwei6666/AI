/***************************************************************
* FileName    : uart2.c
* Description : 控制amouse与MCU通过uart2通信协议处理
* Version     : V1.0
* Author      : mw
* Date        : 20251118
* History     :
**************************************************************/
#include "includes.h"
volatile uart2_dma_t g_uart2_dma;



/***************************************************************
* Name:   void vbus_enable_ctrl(uint8_t level)
* Input : level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:amouse_供电使能控制 高-供电；低-失电
***************************************************************/
void vbus_enable_ctrl(uint8_t level)
{
	HAL_GPIO_WritePin(DEBUG_SWAP_VBUS_GPIO_Port,DEBUG_SWAP_VBUS_Pin,level);
}
/***************************************************************
* Name:   void signal_enable_ctrl(uint8_t level)
* Input : level:0-低电平 1-高电平
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:电机信号切换使能控制 高-PC连amouse；低-PC连主控
***************************************************************/
void signal_enable_ctrl(uint8_t level)
{
	HAL_GPIO_WritePin(DEBUG_SWAP_SIGNAL_GPIO_Port,DEBUG_SWAP_SIGNAL_Pin,level);
}
/***************************************************************
* Name:  void amouse_upload(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:发送amouse上传信号
***************************************************************/
void amouse_upload(void)
{	
	printf("amouse_uploading...\r\n");
	signal_enable_ctrl(ENABLE); //切换信号到amouse
	vbus_enable_ctrl(DISENABLE);
	delay_ms(1000);
	delay_ms(1000);
	delay_ms(1000);
	vbus_enable_ctrl(ENABLE);
}

/***************************************************************
* Name:   void amouse_init(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:amouse初始化
***************************************************************/
void amouse_init(void)
{
	vbus_enable_ctrl(ENABLE);
}

/***************************************************************
* Name:   void uart2_send(uint8_t *buf, uint8_t len)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:计算并添加CRC，然后串口2发送数据
***************************************************************/
void uart2_send(uint8_t *p_buf, uint8_t len)
{
  u32 timeout = 0;

  if (len == 0 || len > MAX_UART2_DMA_SIZE)
    return;

  // 打印调试信息
  if (g_uart2_dma.reg != REG_GEAR)
  {
    printf("[u2_tx=%d]:", len);
    for (u8 i = 0; i < len; i++)
    {
      printf("0x%02X ", p_buf[i]);
    }
    printf("\r\n");
  }

  // 等待上一次发送完成（带超时保护）
  timeout = HAL_GetTick();
  while (g_uart2_dma.tx_busy)
  {
    if (HAL_GetTick() - timeout > 50) // 50ms超时
    {
      g_uart2_dma.tx_busy = 0;
      break;
    }
  }

  // 复制数据到发送缓冲区
  memcpy((void *)g_uart2_dma.tx, p_buf, len);

  // 启动DMA发送
  g_uart2_dma.tx_busy = 1;
  HAL_UART_Transmit_DMA(&huart2, (uint8_t *)g_uart2_dma.tx, len);
}


/***************************************************************
* Name:   print_tx_complete()
* Description: 发送完成回调，清除忙标志
***************************************************************/
void uart2_tx_complete(void)
{
  g_uart2_dma.tx_busy = 0;
}
/***************************************************************
* Name:  void read_regs(uint8_t slave, uint16_t addr, uint16_t num)
* Input : slave:从机地址 addr:起始寄存器地址 num:寄存器数量
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:读多个寄存器请求 (功能码 0x03) 发送给从机地址，读多少个寄存器数据
***************************************************************/
void read_regs(uint8_t slave, uint16_t addr, uint16_t num)
{
	uint8_t buf[8] = {0}; 

	buf[0] = slave;												// 从机地址
	buf[1] = CMDR_REGS;										// 功能码：读多个寄存器
	buf[2] = addr >> 8;										// 地址高字节
	buf[3] = addr & 0xFF;									// 地址低字节
	buf[4] = num >> 8;										// 个数高字节
	buf[5] = num & 0xFF;									// 个数低字节
	uint16_t crc = modbus_crc16(buf, 6);	// 计算CRC校验值（不包括最后的2个CRC字节）
	buf[6] = crc & 0xFF;									// CRC低位在前
	buf[7] = crc >> 8;										// CRC高位在后

	uart2_send(buf, sizeof(buf));
}

/***************************************************************
* Name:  void write_reg(uint8_t slave, uint16_t addr, uint16_t value)
* Input : slave:从机地址 addr:寄存器地址 value:写入的值
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:写给从机单个寄存器数据(功能码 0x05)
***************************************************************/
void write_reg(uint8_t slave, uint16_t addr, uint16_t value)
{
	uint8_t buf[8] = {0}; 

	buf[0] = slave;												// 从机地址
	buf[1] = CMDW_REG;										// 功能码：写单个寄存器
	buf[2] = addr >> 8;										// 地址高字节
	buf[3] = addr & 0xFF;									// 地址低字节
	buf[4] = value >> 8;									// 数据高字节
	buf[5] = value & 0xFF;								// 数据低字节
	uint16_t crc = modbus_crc16(buf, 6);	// 计算CRC校验值（不包括最后的2个CRC字节）
	buf[6] = crc & 0xFF;									// CRC低位在前
	buf[7] = crc >> 8;										// CRC高位在后

	uart2_send(buf, sizeof(buf));
}

/***************************************************************
* Name:  void write_regs(uint8_t slave, uint16_t addr, uint16_t num, uint16_t *values)
* Input : slave:从机地址 addr:起始寄存器地址 num:寄存器数量 values:写入的数据数组
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:写给从机多个寄存器数据(功能码 0x10)
***************************************************************/
void write_regs(uint8_t slave, uint16_t addr, uint16_t num, uint16_t *p_values)
{
	if (num == 0 || p_values == NULL || num > 123)  //参数校验
	{
		printf("write_regs_err: num=%d\r\n", num);
		return;
	}

	uint8_t buf[256] = {0};           
	uint16_t len = 0;
	
	buf[len++] = slave;													//从机地址
	buf[len++] = CMDW_REGS;											//功能码：写多个寄存器
	buf[len++] = addr >> 8;											//地址高字节
	buf[len++] = addr & 0xFF;										//地址低字节
	buf[len++] = num >> 8;											//个数高字节
	buf[len++] = num & 0xFF;										//个数低字节
	buf[len++] = num * 2;												//数据字节总数
	for(uint8_t i = 0; i < num; i++)						// 添加数据
	{
		buf[len++] = (p_values[i] >> 8) & 0xFF;			// 数据高字节
		buf[len++] = p_values[i] & 0xFF;						// 数据低字节
	}
	uint16_t crc = modbus_crc16(buf, len);			// 计算CRC校验值（不包括最后的2个CRC字节）
	buf[len++] = crc & 0xFF;										// CRC低位在前
	buf[len++] = crc >> 8;											// CRC高位在后

	uart2_send(buf, len);
}




/***************************************************************
* Name:   void read_regs_ack(uint8_t device_address, uint8_t read_num, uint16_t *registers, uint8_t reg_count)
* Input : device_address:从机地址 read_num:读取的字节数 registers:寄存器值
* Output: void 
* Return: void
* Author: mw
* Revise: V1.0
* Description: 读多个寄存器的返回值  (功能码 0x03) 从机地址要读的地址寄存器返回值
***************************************************************/
void read_regs_ack(uint8_t slave, uint16_t num, uint16_t *p_values)
{
	if (p_values == NULL || num == 0 || num > 123) 
	{
		printf("read_regs_ack_err: num=%d\r\n", num);
		return;
	}

	uint8_t buf[256] = {0};  
	uint16_t len = 0;
	
	buf[len++] = slave;													// 从机地址
	buf[len++] = CMDR_REGS;											// 功能码：读多个寄存器
	buf[len++] = num * 2;												// 读取数据的总字节数
	for(uint8_t i = 0; i < num; i++)						// 添加数据
	{
		buf[len++] = (p_values[i] >> 8) & 0xFF;			// 数据高字节
		buf[len++] = p_values[i] & 0xFF;						// 数据低字节
	}
	uint16_t crc = modbus_crc16(buf, len);			// 计算CRC校验值（不包括最后的2个CRC字节）
	buf[len++] = crc & 0xFF;										// CRC低位在前
	buf[len++] = crc >> 8;											// CRC高位在后

	uart2_send(buf, len);
}

/*****************************************************************************
**                            End of File
******************************************************************************/

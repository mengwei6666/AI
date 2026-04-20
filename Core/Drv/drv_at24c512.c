/***************************************************************
* FileName    : drv_at24c512.c
* Description : AT24C512动文件
* Version     : V1.4
* Author      : taozhuo
* Date        : 20241226
* History     :
**************************************************************/
#include "includes.h" 

/***************************************************************
* Name:   static void at24c512_delay(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:I2C总线位延迟，最快400KHz
***************************************************************/
static void at24c512_delay(void)
{
	delay_us(5);
}

/***************************************************************
* Name:   static void at24c512_i2c_start(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:I2C产生起始信号
*             当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号
***************************************************************/
static void at24c512_i2c_start(void)
{
	AT24C512_SDA_H;
	AT24C512_SCL_H;
	at24c512_delay();
	AT24C512_SDA_L;
	at24c512_delay();
	AT24C512_SCL_L;
	at24c512_delay();
}

/***************************************************************
* Name:   static void at24c512_i2c_stop(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CPU发起I2C总线停止信号
*             当SCL高电平时，SDA出现一个上跳沿表示I2C总线停止信号
***************************************************************/
static void at24c512_i2c_stop(void)
{
	AT24C512_SCL_L;
	AT24C512_SDA_L;
	at24c512_delay();
	AT24C512_SCL_H;
	at24c512_delay();
	AT24C512_SDA_H;
	at24c512_delay();
}

/***************************************************************
* Name:   static u8 at24c512_i2c_wait_ack(void)
* Input : void
* Output: void
* Return: TRUE-正确应答 FALSE-无响应
* Author: taozhuo
* Revise: V1.0
* Description:CPU产生一个时钟，并读取器件的ACK应答信号
*             释放SDA后，SCL在脉冲高电平时，读取SDA为低电平则为ACK应答信号
***************************************************************/
static u8 at24c512_i2c_wait_ack(void)
{
	u8 ret = FALSE;

	AT24C512_SCL_L;
	at24c512_delay();
	AT24C512_SDA_H;//CPU释放SDA总线
	at24c512_delay();
	AT24C512_SCL_H;//CPU驱动SCL = 1, 此时器件会返回ACK应答
	at24c512_delay();
	if(AT24C512_SDA_READ)//CPU读取SDA口线状态
	{
		printf("<<<I2C WAIT ACK FALSE ! >>>\r\n");
		ret = FALSE;
	}
	else
	{
		ret = TRUE;
	}
	AT24C512_SCL_L;
	at24c512_delay();
	return ret;
}

/***************************************************************
* Name:   static void at24c512_i2c_ack(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CPU产生一个ACK信号
*             SDA拉低电平，在SCL脉冲高电平时，让从机读取SDA为低电平则为产生ACK信号（即发送一个0的bit）
***************************************************************/
static void at24c512_i2c_ack(void)
{
	AT24C512_SDA_L;//CPU驱动SDA = 0
	at24c512_delay();
	AT24C512_SCL_H;//CPU产生1个时钟
	at24c512_delay();
	AT24C512_SCL_L;
	at24c512_delay();
	AT24C512_SDA_H;//CPU释放SDA总线
}

/***************************************************************
* Name:   static void at24c512_i2c_no_ack(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:CPU产生一个NACK信号
*             SDA释放，在SCL脉冲高电平时，让从机读取SDA为高电平则为产生NACK信号（即发送一个1的bit）
***************************************************************/
static void at24c512_i2c_no_ack(void)
{
	AT24C512_SCL_L;
	at24c512_delay();
	AT24C512_SDA_H;
	at24c512_delay();
	AT24C512_SCL_H;
	at24c512_delay();
	AT24C512_SDA_L;
	at24c512_delay();
}

/***************************************************************
* Name:   static void at24c512_i2c_write_byte(u8 data)
* Input : data:待发送的数据
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:I2C发送一个字节
***************************************************************/
static void at24c512_i2c_write_byte(u8 data)
{
	u8 i = 0;

	AT24C512_SCL_L;

	/*先发送字节的高位bit7*/
	for(i=0;i<8;i++)
	{
		if(data & 0x80)
		{
			AT24C512_SDA_H;
		}
		else
		{
			AT24C512_SDA_L;
		}
		at24c512_delay();
		AT24C512_SCL_H;
		at24c512_delay();
		AT24C512_SCL_L;
		if(i == 7)
		{
			AT24C512_SDA_H;//释放总线
		}
		data <<= 1;//左移一个bit
		at24c512_delay();
	}
}

/***************************************************************
* Name:   static u8 at24c512_i2c_read_byte(void)
* Input : void
* Output: void
* Return: 读取到的一个字节
* Author: taozhuo
* Revise: V1.0
* Description:从I2C设备读取一字节
***************************************************************/
static u8 at24c512_i2c_read_byte(void)
{
	u8 i = 0;
	u8 value = 0;

	AT24C512_SDA_H;
	
	/*读到第1个bit为数据的bit7*/
	for(i=0;i<8;i++)
	{
		value <<= 1;
		AT24C512_SCL_L;
		at24c512_delay();
		AT24C512_SCL_H;
		at24c512_delay();
		if(AT24C512_SDA_READ)
		{
			value++;
		}
	}
	AT24C512_SCL_L;
	return value;
}

/***************************************************************
* Name:   static void at24c512_i2c_config(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512的I2C默认都输出高电平，并发出一个停止信号
***************************************************************/
static void at24c512_i2c_config(void)
{
	AT24C512_SDA_H;
	AT24C512_SCL_H;

	/*给一个停止信号, 复位I2C总线上的所有设备到待机模式*/
	at24c512_i2c_stop();
}

/***************************************************************
* Name:   u8 at24c512_i2c_check_device(u8 dev_addr)
* Input : dev_addr:设备的I2C总线地址
* Output: void
* Return: TRUE-设备存在 FALSE-设备未响应
* Author: taozhuo
* Revise: V1.0
* Description:检测I2C总线设备，CPU发送设备地址，然后读取设备应答来判断该设备是否存在
***************************************************************/
u8 at24c512_i2c_check_device(u8 dev_addr)
{
	u8 ack = FALSE;

	AT24C512_SDA_H;//释放总线
	AT24C512_SCL_H;//释放总线
	if(AT24C512_SDA_READ && AT24C512_SCL_READ)//判断是否有上拉
	{
		/*发送开始信号*/
		at24c512_i2c_start();

		/*发送设备地址+读写控制bit(0-写；1-读) bit7 先传*/
		at24c512_i2c_write_byte(dev_addr | 0x00);
		
		/*检测设备的ACK应答*/
		ack = at24c512_i2c_wait_ack();
		
		/*发送停止信号*/
		at24c512_i2c_stop();

		return ack;
	}
	
	return FALSE;//I2C总线异常
}

/***************************************************************
* Name:   u8 at24c512_write_byte(u8 dev_addr, u16 rom_addr, u8 data)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节) data:待发送的一个字节
* Output: void
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C向指定地址写一个字节
***************************************************************/
u8 at24c512_write_byte(u8 dev_addr, u16 rom_addr, u8 data)
{
	at24c512_i2c_start();

	/*前7位是地址，bit0是读写标志(0-写；1-读)*/
	at24c512_i2c_write_byte(dev_addr | 0x00);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	/*存储地址占两个字节，先写高8位，再写低8位，每写一个字节需要等待应答*/
	at24c512_i2c_write_byte((u8)(rom_addr>>8));
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	at24c512_i2c_write_byte((u8)rom_addr);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}

	at24c512_i2c_write_byte(data);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	at24c512_i2c_stop();
	return TRUE;
}

/***************************************************************
* Name:   u8 at24c512_write_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节) len:数据长度(AT24C512一页最多128Byte) p_buf:待发送数据
* Output: void
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C向指定地址写len个字节，一次最多写128字节（AT24C512有512页，每页128Byte，一次最多写1页，多页需要分页写）
***************************************************************/
u8 at24c512_write_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf)
{
	u8 i = 0;
	u8 write_len = 0;
	
	/*一次最多写1页数据(128字节)*/
	if(len > AT24C512_PAGE_BYTES)
	{
		return FALSE;
	}

	/*若写入的地址跨页，需要分两次写入*/
	while(len)
	{
		if((rom_addr%AT24C512_PAGE_BYTES)+len > AT24C512_PAGE_BYTES)//判断是否跨页
		{
			write_len = AT24C512_PAGE_BYTES-(rom_addr%AT24C512_PAGE_BYTES);
		}
		else//未跨页
		{
			write_len = len;
		}

		/*起始信号*/
		at24c512_i2c_start();
		
		/*前7位是地址，bit0是读写标志(0-写；1-读)*/
		at24c512_i2c_write_byte(dev_addr | 0x00);
		if(FALSE == at24c512_i2c_wait_ack())
		{
			at24c512_i2c_stop();
			return FALSE;
		}
		
		/*存储地址占两个字节，先写高8位，再写低8位，每写一个字节需要等待应答*/
		at24c512_i2c_write_byte((u8)(rom_addr>>8));
		if(FALSE == at24c512_i2c_wait_ack())
		{
			at24c512_i2c_stop();
			return FALSE;
		}
		at24c512_i2c_write_byte((u8)rom_addr);
		if(FALSE == at24c512_i2c_wait_ack())
		{
			at24c512_i2c_stop();
			return FALSE;
		}
		
		/*写数据*/
		for(i=0;i<write_len;i++)
		{
			at24c512_i2c_write_byte(p_buf[i]);
			if (FALSE == at24c512_i2c_wait_ack())
			{
				at24c512_i2c_stop();
				return FALSE;
			}
		}
		
		/*结束信号*/
		at24c512_i2c_stop();
		
		/*更新地址和待写数据及长度*/
		rom_addr += write_len;
		p_buf += write_len;
		len -= write_len;
		if(len > 0)//还需要再写一次
		{
			delay_ms(100);//连续写需要延时一下
		}
	}
	return TRUE;
}

/***************************************************************
* Name:   u8 at24c512_write_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节) len:数据长度 p_buf:待发送数据
* Output: void
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C向指定地址写len个字节
***************************************************************/
u8 at24c512_write_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf)
{
	u16 pages = 0;//待读数据总共占的页数

	/*加锁，防止读写数据时任务切换*/

	
	/*获取待写完整页数*/
	pages = len / AT24C512_PAGE_BYTES;
	
	/*按页写数据*/
	while(pages)
	{
		if(FALSE == at24c512_write_page(dev_addr, rom_addr, AT24C512_PAGE_BYTES, p_buf))
		{

			return FALSE;
		}
		rom_addr += AT24C512_PAGE_BYTES;
		p_buf += AT24C512_PAGE_BYTES;
		pages--;
		

		delay_ms(100);//连续写需要延时一下(加锁后不能用osdelay_ms,解锁后可用)

	}
	
	/*判断最后一页是否是完整一页*/
	if((len % AT24C512_PAGE_BYTES) != 0)
	{
		if(FALSE == at24c512_write_page(dev_addr, rom_addr, (len % AT24C512_PAGE_BYTES), p_buf))
		{

			return FALSE;
		}
	}
	return TRUE;
}

/***************************************************************
* Name:   u8 at24c512_read_byte(u8 dev_addr, u16 rom_addr, u8 *p_data)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节)
* Output: p_data:读到的数据
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C从指定地址读1个字节
***************************************************************/
u8 at24c512_read_byte(u8 dev_addr, u16 rom_addr, u8 *p_data)
{
	at24c512_i2c_start();

	/*前7位是地址，bit0是读写标志(0-写；1-读)*/
	at24c512_i2c_write_byte(dev_addr | 0x00);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	/*存储地址占两个字节，先写高8位，再写低8位，每写一个字节需要等待应答*/
	at24c512_i2c_write_byte((u8)(rom_addr>>8));
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	at24c512_i2c_write_byte((u8)rom_addr);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	at24c512_i2c_start();

	/*前7位是地址，bit0是读写标志(0-写；1-读)*/
	at24c512_i2c_write_byte(dev_addr | 0x01);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	*p_data = at24c512_i2c_read_byte();
	at24c512_i2c_no_ack();
	at24c512_i2c_stop();
	return TRUE;
}

/***************************************************************
* Name:   u8 at24c512_read_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节) len:数据长度(AT24C512一页最多128Byte)
* Output: p_buf:读到的数据
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C向指定地址读len个字节，一次最多读128字节（AT24C512有512页，每页128Byte，一次最多读1页，多页需要分页读）
***************************************************************/
u8 at24c512_read_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf)
{
	if(len > AT24C512_PAGE_BYTES)//一次最多读1页数据(128字节)
	{
		return FALSE;
	}

	at24c512_i2c_start();

	/*前7位是地址，bit0是读写标志(0-写；1-读)*/
	at24c512_i2c_write_byte(dev_addr | 0x00);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}

	/*存储地址占两个字节，先写高8位，再写低8位，每写一个字节需要等待应答*/
	at24c512_i2c_write_byte((u8)(rom_addr>>8));
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	at24c512_i2c_write_byte((u8)rom_addr);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	at24c512_i2c_start();

	/*前7位是地址，bit0是读写标志(0-写；1-读)*/
	at24c512_i2c_write_byte(dev_addr | 0x01);
	if(FALSE == at24c512_i2c_wait_ack())
	{
		at24c512_i2c_stop();
		return FALSE;
	}
	
	while (len)
	{
		*p_buf = at24c512_i2c_read_byte();
		if(len == 1)//读最后一个字节时不作响应
		{
			at24c512_i2c_no_ack();
		}
		else
		{
			at24c512_i2c_ack();
		}
		p_buf++;
		len--;
	}
	at24c512_i2c_stop();
	return TRUE;
}

/***************************************************************
* Name:   u8 at24c512_read_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf)
* Input : dev_addr:设备的I2C总线地址 rom_addr:存储地址(注意：AT24C512占2个字节) len:数据长度
* Output: p_buf:读到的数据
* Return: TRUE-写数据正确 FALSE-写数据错误
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512通过I2C从指定地址读len个字节
***************************************************************/
u8 at24c512_read_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf)
{
	u16 pages = 0;//待读数据总共占的页数

	/*加锁，防止读写数据时任务切换*/

	
	/*获取待读完整页数*/
	pages = len / AT24C512_PAGE_BYTES;
	
	/*按页读取数据*/
	while(pages)
	{
		if(FALSE == at24c512_read_page(dev_addr, rom_addr, AT24C512_PAGE_BYTES, p_buf))
		{
			return FALSE;
		}
		rom_addr += AT24C512_PAGE_BYTES;
		p_buf += AT24C512_PAGE_BYTES;
		pages--;
		printf("Reading page at addr 0x%04X, pages %d\n", rom_addr, pages);

		delay_ms(5);//连续读需要延时一下(加锁后不能用osdelay_ms,解锁后可用)

	}
	/*判断最后一页是否是完整一页*/
	if((len % AT24C512_PAGE_BYTES) != 0)
	{
		if(FALSE == at24c512_read_page(dev_addr, rom_addr, (len % AT24C512_PAGE_BYTES), p_buf))
		{
			return FALSE;
		}
	}
	return TRUE;
}

/***************************************************************
* Name:   void at24c512_init(void)
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:AT24C512初始化
***************************************************************/
void at24c512_init(void)
{
	at24c512_i2c_config();//初始化I2C配置
}

/*****************************************************************************
**                            End of File
******************************************************************************/

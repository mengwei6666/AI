/***************************************************************
* FileName    : boot_info.c
* Description : APP程序与Bootloader关键信息交互c文件
* Version     : V1.0
* Author      : taozhuo
* Date        : 20250305
* History     :
**************************************************************/
#include <stdio.h>
#include "boot_info.h"
#include "stm32f4xx_hal.h"

// 字符串化宏
#define STR(x) #x
#define STRINGIFY(x) STR(x)

#define TERMINAL_PROJECT_CODE   0x0761//APP程序的项目代码，如0x0034表示003-4
#define PROJECT_CODE ">->->ProjectCode:" STRINGIFY(TERMINAL_PROJECT_CODE) "<-<-<" // 生成版本字符串
#define SOFT_VERSION ">->->SoftVersion:" STRINGIFY(TERMINAL_SOFT_VERSION) "<-<-<" // 生成版本字符串

#define TERMINAL_UART2_ADDR     31//串口2识别的modbus地址(0-31,255表示不判断地址,也可定义程序内的变量)
#define TERMINAL_UART3_ADDR     31//串口3识别的modbus地址(0-31,255表示不判断地址,也可定义程序内的变量)
#define TERMINAL_UART4_ADDR     31//串口4识别的modbus地址(0-31,255表示不判断地址,也可定义程序内的变量)

/***************************************************************
* Name:   update_bootloader_info()
* Input : void
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:更新Bootloader相关的信息到flash中(升级标志，项目代码，软件版本，串口2地址，串口3地址，串口4地址)
***************************************************************/
void update_bootloader_info(void)
{
	uint8_t i = 0;
	int project_code = 0;
	int soft_version = 0;
	boot_param_t boot_param = {0};

	/*定义软件版本和项目代码的字符串(生成的烧录文件会有体现)*/
	sscanf(PROJECT_CODE, "%*19s%4x%*5s", &project_code);//项目代码
	sscanf(SOFT_VERSION, "%*19s%4x%*5s", &soft_version);//软件版本

	/*判断软件版本及项目代码一至后更新到flash，否则不向执行*/
	if ((project_code == TERMINAL_PROJECT_CODE)&&
			(soft_version == TERMINAL_SOFT_VERSION))
	{
		/*先读出数据再判断是否有变更*/
		mcu_flash_read_buf(FLASH_PARAM_SAVE_ADDRESS, (uint32_t*)(&boot_param), sizeof(boot_param_t));

		/*判断数据是否有变更*/
		if( (boot_param.upgrade_st != 0x0005)||
				(boot_param.slaver_code != project_code)||
				(boot_param.slaver_version != soft_version)||
				(boot_param.uart2_addr != TERMINAL_UART2_ADDR)||
				(boot_param.uart3_addr != TERMINAL_UART3_ADDR)||
				(boot_param.uart4_addr != TERMINAL_UART4_ADDR))
		{
			/*更新变量再存储*/
			boot_param.upgrade_st = 0x0005;
			boot_param.slaver_code = project_code;
			boot_param.slaver_version = soft_version;
			boot_param.uart2_addr = TERMINAL_UART2_ADDR;
			boot_param.uart3_addr = TERMINAL_UART3_ADDR;
			boot_param.uart4_addr = TERMINAL_UART4_ADDR;

			/*先擦除再存储*/
			if ((DEAL_FLASH_OK == mcu_flash_erase_buf(FLASH_PARAM_SAVE_ADDRESS, sizeof(boot_param_t)))&&//擦除参数存储的Flash操作OK
					(DEAL_FLASH_OK == mcu_flash_write_buf(FLASH_PARAM_SAVE_ADDRESS, (uint8_t*)(&boot_param), sizeof(boot_param_t))))//参数存储
			{
				return;
			}
			else
			{
				printf("[BootloaderInfo]:Write Flash Error!!!\r\n");
			}
		}
		else
		{
			return;
		}
	}
	else
	{
		printf("[BootloaderInfo]:Soft Version or Project Code Check Error!!!\r\n");
	}

	/*若更新信息失败，则打印10次提示信息*/
	for(i=0;i<10;i++)
	{
		delay_ms(500);//延时一下
		printf("[BootloaderInfo]:Update bootloader info fail!!!\r\n");
	}
}


/************STM32F407ZE内部FLASH读写操作(Flash为512kB，RAM为128kB+64kB)************/

/***************************************************************
* Name:   get_sector()
* Input : addr:待操作的FLASH地址
* Output: void
* Return: 该地址属于第几扇区(0-11)
* Author: taozhuo
* Revise: V1.0
* Description:根据地址判断所有的FLASH扇区(STM32F407的有多种大小)
***************************************************************/
uint32_t get_sector(uint32_t addr)
{
	uint32_t sector = 0;

	if((addr < ADDR_FLASH_SECTOR_1) && (addr >= ADDR_FLASH_SECTOR_0))
	{
		sector = FLASH_SECTOR_0;
	}
	else if((addr < ADDR_FLASH_SECTOR_2) && (addr >= ADDR_FLASH_SECTOR_1))
	{
		sector = FLASH_SECTOR_1;
	}
	else if((addr < ADDR_FLASH_SECTOR_3) && (addr >= ADDR_FLASH_SECTOR_2))
	{
		sector = FLASH_SECTOR_2;
	}
	else if((addr < ADDR_FLASH_SECTOR_4) && (addr >= ADDR_FLASH_SECTOR_3))
	{
		sector = FLASH_SECTOR_3;
	}
	else if((addr < ADDR_FLASH_SECTOR_5) && (addr >= ADDR_FLASH_SECTOR_4))
	{
		sector = FLASH_SECTOR_4;
	}
	else if((addr < ADDR_FLASH_SECTOR_6) && (addr >= ADDR_FLASH_SECTOR_5))
	{
		sector = FLASH_SECTOR_5;
	}
	else if((addr < ADDR_FLASH_SECTOR_7) && (addr >= ADDR_FLASH_SECTOR_6))
	{
		sector = FLASH_SECTOR_6;
	}
	else if((addr < ADDR_FLASH_SECTOR_8) && (addr >= ADDR_FLASH_SECTOR_7))
	{
		sector = FLASH_SECTOR_7;
	}
	else if((addr < ADDR_FLASH_SECTOR_9) && (addr >= ADDR_FLASH_SECTOR_8))
	{
		sector = FLASH_SECTOR_8;
	}
	else if((addr < ADDR_FLASH_SECTOR_10) && (addr >= ADDR_FLASH_SECTOR_9))
	{
		sector = FLASH_SECTOR_9;
	}
	else if((addr < ADDR_FLASH_SECTOR_11) && (addr >= ADDR_FLASH_SECTOR_10))
	{
		sector = FLASH_SECTOR_10;
	}
	else
	{
		sector = FLASH_SECTOR_11;
	}

	return sector;
}

/***************************************************************
* Name:   mcu_flash_read_word()
* Input : addr:待读取的MCU内部FLASH的地址
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:从MCU内部FLASH指定地址读取1个字(即4个字节的数据)
***************************************************************/
uint32_t mcu_flash_read_word(uint32_t addr)
{
	return *(uint32_t*)addr;
}

/***************************************************************
* Name:   mcu_flash_read_buf()
* Input : addr:待读取的MCU内部FLASH的首地址 len:待读取的数据长度
* Output: p_buf:读取到的数据指针
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description:从MCU内部FLASH指定地址读取len个字节(注：一次需要读取1个字即4字节)
***************************************************************/
void mcu_flash_read_buf(uint32_t addr, uint32_t *p_buf, uint16_t len)
{
	uint32_t i = 0;

	/*连续的读取数据*/
	for(i=0; i<((len%4)?(len/4+1):(len/4)); i++)
	{
		p_buf[i] = mcu_flash_read_word(addr);//读取4个字节
		addr += 4;//偏移4个字节
	}
}

/***************************************************************
* Name:   mcu_flash_write_buf()
* Input : addr:待读取的MCU内部FLASH的首地址 p_buf:待写数据的指针 wLen:待写字节长度(必须为4的倍数)
* Output: void
* Return: void
* Author: taozhuo
* Revise: V1.0
* Description: 向MCU内部FLASH指定地址写入wLen(必须为4的倍数)个字节的数据
***************************************************************/
flash_deal_status_t mcu_flash_write_buf(uint32_t addr, uint8_t *p_buf, uint32_t wLen)
{
	uint32_t i = 0;
	uint32_t write_data = 0;
	flash_deal_status_t flash_status = DEAL_FLASH_OK;

	/*操作前先解锁FLASH并清除一些异常状态标识*/
	HAL_FLASH_Unlock();
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_OPERR|FLASH_FLAG_WRPERR|FLASH_FLAG_PGAERR|FLASH_FLAG_PGPERR|FLASH_FLAG_PGSERR);

	/*循环写入数据(每次写入一个字即4个字节)*/
	for (i=0; (i < (wLen/4)) && (flash_status == DEAL_FLASH_OK); i++)
	{
		/*判断地址是否溢出*/
		if (FLASH_APP_END_ADDRESS <= addr)
		{
			flash_status |= DEAL_FLASH_ERROR_SIZE;
		}
		else
		{
			/*根据MCU的大小端模式向FLASH中写入一个字(小端模式)*/
			write_data = ((uint32_t)p_buf[4*i+3]<<24) + ((uint32_t)p_buf[4*i+2]<<16) + ((uint32_t)p_buf[4*i+1]<<8) + p_buf[4*i];


			/*在写FLASH前判断是否已经擦除过*/
			if(0xFFFFFFFF == mcu_flash_read_word(addr))
			{
				if (HAL_OK != HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, write_data))
				{
					flash_status |= DEAL_FLASH_ERROR_WRITE;
				}
			}
			else//若未擦除，则操作失败
			{
				flash_status |= DEAL_FLASH_ERROR;
			}

			/*将写入的字读出来核对*/
			if (write_data != mcu_flash_read_word(addr))
			{
				flash_status |= DEAL_FLASH_ERROR_READBACK;
			}

			/*地址移位，准备下一个字写操作*/
			addr += 4;
		}
	}

	/*操作后给FLASH上锁*/
	HAL_FLASH_Lock();

	return flash_status;
}

/***************************************************************
* Name:   mcu_flash_erase_buf()
* Input : addr:待擦除的首地址 total_bytes:总字节数
* Output: void
* Return: Flash的擦除状态
* Author: taozhuo
* Revise: V1.0
* Description:根据需要写入的字节数擦除从特定首地址开始的页
*             STM32F407 Flash的扇区有多种大小，擦除时根据扇区号擦除扇区
***************************************************************/
flash_deal_status_t mcu_flash_erase_buf(uint32_t addr, uint32_t total_bytes)
{
	uint32_t i = 0;
	uint32_t err = 0u;
	uint32_t end_sector = 0;
	uint32_t start_sector = 0;
	FLASH_EraseInitTypeDef erase_init;
	flash_deal_status_t flash_status = DEAL_FLASH_OK;

	/*先计算获取要擦除的起始扇区和结束扇区号*/
	start_sector = get_sector(addr);//起始扇区号
	end_sector = get_sector(addr+total_bytes-1);//结束扇区号

	/*因擦除FLASH时会停用所有取指指令导致不能及时喂狗，将擦除改为每擦除一个扇区喂一次狗的方式，不批量擦除*/
	for(i=start_sector;i<=end_sector;i++)
	{
		/*操作前先解锁FLASH并清除一些异常状态标识*/
		HAL_FLASH_Unlock();
		__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_OPERR|FLASH_FLAG_WRPERR|FLASH_FLAG_PGAERR|FLASH_FLAG_PGPERR|FLASH_FLAG_PGSERR);

		/*更新擦除参数*/
		erase_init.TypeErase = TYPEERASE_SECTORS;//按扇区擦除的模式
		erase_init.Sector = i;//起始扇区
		erase_init.NbSectors = 1;//需要擦除的扇区个数
		erase_init.VoltageRange = VOLTAGE_RANGE_3;//供电电压范围

		/*执行擦除操作*/
		if (HAL_OK == HAL_FLASHEx_Erase(&erase_init, &err))
		{
			flash_status = DEAL_FLASH_OK;
		}
		else
		{
			printf("HAL_FLASHEx_Erase, Error = %d\r\n",err);
			flash_status = DEAL_FLASH_ERROR;
		}

		/*操作后给FLASH上锁*/
		HAL_FLASH_Lock();
	}

	return flash_status;
}

/*****************************************************************************
**                            End of File
******************************************************************************/

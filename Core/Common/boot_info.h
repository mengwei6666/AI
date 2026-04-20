/***************************************************************
* FileName    : boot_info.h
* Description : APP程序与Bootloader关键信息交互头文件
* Version     : V1.0
* Author      : taozhuo
* Date        : 20250305
* History     :
**************************************************************/
#ifndef _BOOT_INFO_H_
#define _BOOT_INFO_H_
#include <stdint.h>

/* 注：booltloader尽量不使用代码等级优化有不能跳转的风险‌
 * 引导程序地址范围：0x08000000 - 0x08007FFF (共32kB)
 * 参数存储地址范围：0x08008000 - 0x0800BFFF (共16kB)
 * 用户程序地址范围：0x0800C000 - 0x0807FFFF (共464kB)(用户程序偏移：0xC000)
 * */
#define FLASH_PARAM_SAVE_ADDRESS ((uint32_t)0x08008000u)//参数存储起始地址(必须为一页的首地址)
#define FLASH_APP_START_ADDRESS  ((uint32_t)0x0800C000u)//应用程序的起始地址(必须为一页的首地址)
#define FLASH_APP_END_ADDRESS    ((uint32_t)0x0807FFFFu-0x10u)//结束地址并预留部分空间(Flash为512kB)

/*STM32F407的扇区大小定义*/
#define ADDR_FLASH_SECTOR_0      ((uint32_t)0x08000000) /* Base @ of Sector 0, 16 Kbyte */
#define ADDR_FLASH_SECTOR_1      ((uint32_t)0x08004000) /* Base @ of Sector 1, 16 Kbyte */
#define ADDR_FLASH_SECTOR_2      ((uint32_t)0x08008000) /* Base @ of Sector 2, 16 Kbyte */
#define ADDR_FLASH_SECTOR_3      ((uint32_t)0x0800C000) /* Base @ of Sector 3, 16 Kbyte */
#define ADDR_FLASH_SECTOR_4      ((uint32_t)0x08010000) /* Base @ of Sector 4, 64 Kbyte */
#define ADDR_FLASH_SECTOR_5      ((uint32_t)0x08020000) /* Base @ of Sector 5, 128 Kbyte */
#define ADDR_FLASH_SECTOR_6      ((uint32_t)0x08040000) /* Base @ of Sector 6, 128 Kbyte */
#define ADDR_FLASH_SECTOR_7      ((uint32_t)0x08060000) /* Base @ of Sector 7, 128 Kbyte */
#define ADDR_FLASH_SECTOR_8      ((uint32_t)0x08080000) /* Base @ of Sector 8, 128 Kbyte */
#define ADDR_FLASH_SECTOR_9      ((uint32_t)0x080A0000) /* Base @ of Sector 9, 128 Kbyte */
#define ADDR_FLASH_SECTOR_10     ((uint32_t)0x080C0000) /* Base @ of Sector 10, 128 Kbyte */
#define ADDR_FLASH_SECTOR_11     ((uint32_t)0x080E0000) /* Base @ of Sector 11, 128 Kbyte */

/*定义FLASH操作的状态*/
typedef enum
{
	DEAL_FLASH_OK             = 0x00u,//操作成功
	DEAL_FLASH_ERROR_SIZE     = 0x01u,//数据太长
	DEAL_FLASH_ERROR_WRITE    = 0x02u,//写失败
	DEAL_FLASH_ERROR_READBACK = 0x04u,//写成功，但读出后核对内容错误
	DEAL_FLASH_ERROR          = 0xFFu //操作失败
} flash_deal_status_t;

/*bootloader终端参数(会存储),注意需要8字节对齐*/
typedef struct
{
	uint8_t reserve1[1];    //预留，备用以及8字节对齐
	uint16_t soft_version;  //Boot程序软件版本号，如0x1234表示V1.2.34版
	uint16_t upgrade_st;    //升级状态(0-正常 1-进入升级模式 2-升级中 3-升级完成 4-固件异常 5-升级成功)
	uint16_t slaver_code;   //用户程序项目代码
	uint16_t slaver_version;//用户程序软件版本
	uint8_t uart2_addr;     //串口2识别的modbus地址(0-31,255表示不判断地址)
	uint8_t uart3_addr;     //串口3识别的modbus地址(0-31,255表示不判断地址)
	uint8_t uart4_addr;     //串口4识别的modbus地址(0-31,255表示不判断地址)
	uint8_t reserve2[17];   //预留，备用以及8字节对齐

	uint16_t flag;          //值为0x55AA, 若不是则参数有问题, 用于Flash读出时检查
}boot_param_t;

/*函数声明*/
void update_bootloader_info(void);
uint32_t get_sector(uint32_t addr);
uint32_t mcu_flash_read_word(uint32_t addr);
void mcu_flash_read_buf(uint32_t addr, uint32_t *p_buf, uint16_t len);
flash_deal_status_t mcu_flash_write_buf(uint32_t addr, uint8_t *p_buf, uint32_t len);
flash_deal_status_t mcu_flash_erase_buf(uint32_t addr, uint32_t total_bytes);

#endif

/*****************************************************************************
**                            End of File
******************************************************************************/


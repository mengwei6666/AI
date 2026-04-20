/***************************************************************
* FileName    : drv_at24c512.h
* Description : AT24C512头文件
* Version     : V1.4
* Author      : taozhuo
* Date        : 20241226
* History     :
**************************************************************/
#ifndef _DRV_AT24C512_H_
#define _DRV_AT24C512_H_
#include "includes.h"

#define AT24C512_ADDR         0xA0//设备地址
#define AT24C512_TOTAL_PAGES  512 //AT24C512总共有512页
#define AT24C512_PAGE_BYTES   128 //AT24C512每页有128字节(注意：一次最多读写1页即128字节，若超过128字节，需要分页读写)

/*函数声明*/
u8 at24c512_i2c_check_device(u8 dev_addr);
u8 at24c512_write_byte(u8 dev_addr, u16 rom_addr, u8 data);
u8 at24c512_write_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf);
u8 at24c512_write_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf);
u8 at24c512_read_byte(u8 dev_addr, u16 rom_addr, u8 *p_data);
u8 at24c512_read_page(u8 dev_addr, u16 rom_addr, u8 len, u8 *p_buf);
u8 at24c512_read_buffer(u8 dev_addr, u16 rom_addr, u16 len, u8 *p_buf);
void at24c512_init(void);

#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

/***************************************************************
 * FileName    : drv_key.h
 * Description : 按键驱动头文件
 * Version     : v1.0
 * Author      : mw
 * Date        : 20260205
 * History     :
 **************************************************************/
#ifndef _DRV_KEY_H_
#define _DRV_KEY_H_
#include "includes.h"

#define KEY_NUM 9           // 按键数量
#define DEBOUNCE_MS 20      // 消抖时间
#define LONG_PRESS_MS 1000  // 长按阈值 1秒
#define DOUBLE_PRESS_MS 500 // 双击阈值 500ms

/* 按键处理函数指针类型 */
typedef void (*key_action_t)(void);

/* 按键处理器结构体（表驱动） */
typedef struct
{
  key_action_t single;       // 单击处理函数
  key_action_t double_click; // 双击处理函数
  key_action_t long_press;   // 长按处理函数
  key_action_t release;      // 释放处理函数
  uint8_t special_key;             // 特殊按键标志（按下即触发长按）
} key_handler_t;

/* 按键事件类型 */
typedef enum
{
	KEY_EVT_NONE = 0, // 无事件
	KEY_EVT_SINGLE,   // 单击
	KEY_EVT_DOUBLE,   // 双击
	KEY_EVT_LONG,     // 长按
	KEY_EVT_RELEASE   // 释放事件
} key_evt_t;

/* 按键状态结构体 */
typedef struct
{
	uint8_t id;               // 按键ID
	key_evt_t evt;            // 按键事件
	uint32_t press_tick;      // 按下时间戳
	uint32_t last_press_tick; // 上次按下时间戳
	uint8_t long_flag;        // 长按标志
} key_status_t;

extern key_status_t g_key[KEY_NUM];

/* 底层驱动接口 */
void key_scan(void);
void key_process(void);
void key_func(void);
void key_init(void);
uint8_t key_read(uint8_t id);
#endif

/*********************************************************************************
**                            End of File
*********************************************************************************/

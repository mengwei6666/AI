/***************************************************************
 * FileName    : drv_key.c
 * Description : 按键驱动文件
 * Version     : v1.0
 * Author      : mw
 * Date        : 20260205
 * History     :
 **************************************************************/
#include "includes.h"

key_status_t g_key[KEY_NUM];

/* 按键GPIO映射表 */
static const gpio_para_def_t g_key_gpio[KEY_NUM] =
{
	{KEY_POS1_GPIO_Port, KEY_POS1_Pin},                     // KEY_ID_POS1
	{KEY_POS2_GPIO_Port, KEY_POS2_Pin},                     // KEY_ID_POS2
	{KEY_POS3_GPIO_Port, KEY_POS3_Pin},                     // KEY_ID_POS3
	{KEY_HOME_GPIO_Port, KEY_HOME_Pin},                     // KEY_ID_HOME
	{KEY_Y_OFF_GPIO_Port, KEY_Y_OFF_Pin},                   // KEY_ID_FINE
	{KEY_CLEAN_GPIO_Port, KEY_CLEAN_Pin},                   // KEY_ID_CLEAN
	{KEY_Z_LIMIT_GPIO_Port, KEY_Z_LIMIT_Pin},               // KEY_ID_COARSE
	{KEY_MOTION_RELEASE_GPIO_Port, KEY_MOTION_RELEASE_Pin}, // KEY_ID_FINGER
	{KEY_POS1_POS2_GPIO_Port, KEY_POS1_POS2_Pin}            // KEY_ID_THUMB
};

/* 按键处理器表（表驱动方式） */
static const key_handler_t g_key_handlers[KEY_NUM] =
{
	{pos1_single,					key_null,					pos1_long,				key_null,						false}, // KEY_ID_POS1
	{pos2_single,					key_null,					pos2_long,				key_null,						false}, // KEY_ID_POS2
	{pos3_single,					key_null,					pos3_long,				key_null,						false}, // KEY_ID_POS3
	{home_single,					key_null,					key_null,					key_null,						false}, // KEY_ID_HOME
	{fine_single,					key_null,					key_null,					key_null,						false}, // KEY_ID_FINE
	{key_null,						clean_key_double,	clean_key_long,		clean_key_release,	true}, // KEY_ID_CLEAN (特殊按键：按下即触发长按)
	{coarse_single,				key_null,					key_null,					key_null,						false}, // KEY_ID_COARSE
	{fine_coarse_single,	key_null,					key_null,					key_null,						false}, // KEY_ID_FINGER
	{key_null,						joy_key_double,		joy_key_long,			joy_key_release,		true} // KEY_ID_THUMB (特殊按键：按下即触发长按)
};

/***************************************************************
 * Name:   uint8_t drv_key_read(uint8_t id)
 * Input : id: 按键ID
 * Output: void
 * Return: 按键状态 (0: 按下, 1: 释放)
 * Author: mw
 * Revise: V1.0
 * Description: 读取指定按键的物理状态
 ***************************************************************/
uint8_t key_read(uint8_t id)
{
	if (id >= KEY_NUM)	return 1; // 无效ID返回释放状态
	return HAL_GPIO_ReadPin(g_key_gpio[id].p_gpio_port, g_key_gpio[id].gpio_pin);
}

/***************************************************************
 * Name:   void drv_key_init(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 按键模块初始化
 ***************************************************************/
void key_init(void)
{
	for (uint8_t i = 0; i < KEY_NUM; i++)
	{
		g_key[i].id = i;
		g_key[i].evt = KEY_EVT_NONE;
		g_key[i].press_tick = 0;
		g_key[i].last_press_tick = 0;
		g_key[i].long_flag = false;
	}
}

/***************************************************************
 * Name:   static void key_release(uint8_t id, uint32_t now)
 * Input : id: 按键id, now: 当前时间戳
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V2.1
 * Description: 按键释放时的事件判定函数。当按键从按下状态变为释放状态时调用此函数，根据按下时长判定事件类型：
 * 【事件判定规则】
 * 1. press_time <= DEBOUNCE_MS(20ms)  → 抖动，忽略不处理
 * 2. press_time < LONG_PRESS_MS(1000ms) → 短按：
 *    - 特殊按键(Clean/Thumb) → KEY_EVT_RELEASE
 *    - 普通按键：
 *      · 与上次按下间隔 < 500ms → KEY_EVT_DOUBLE (双击)
 *      · 与上次按下间隔 >= 500ms → KEY_EVT_SINGLE (单击)
 * 3. press_time >= LONG_PRESS_MS → 长按释放 → KEY_EVT_RELEASE
 ***************************************************************/
static void key_release(uint8_t id, uint32_t now)
{
	/* 计算按键按下持续时间 = 当前时间 - 按下时刻 */
	uint32_t press_time = now - g_key[id].press_tick;

	/* 消抖判断：按下时间必须超过消抖阈值才认为是有效按键 */
	if (press_time > DEBOUNCE_MS)
	{
		/* 短按判断：按下时间小于长按阈值 */
		if (press_time < LONG_PRESS_MS)
		{
			/* 普通按键：根据两次按下的时间间隔判断单击或双击
				间隔 < 500ms → 双击
				间隔 >= 500ms → 单击 */
			g_key[id].evt = (now - g_key[id].last_press_tick < DOUBLE_PRESS_MS)? KEY_EVT_DOUBLE: KEY_EVT_SINGLE;
			/* 特殊按键（如Clean、Thumb）：短按释放时触发RELEASE事件 */
			if (g_key_handlers[id].special_key && g_key[id].evt == KEY_EVT_SINGLE)
			{
				g_key[id].evt = KEY_EVT_RELEASE;
			}
		}
		else
		{
			/* 长按释放：触发RELEASE事件（长按事件在key_scan中已触发） */
			g_key[id].evt = KEY_EVT_RELEASE;
		}

		/* 更新状态：记录本次按下时间，用于下次双击判定 */
		g_key[id].last_press_tick = now;
		/* 清零按下时间戳，表示当前无按键按下 */
		g_key[id].press_tick = 0;
		/* 清除长按标志 */
		g_key[id].long_flag = false;
	}
	/* else: 按下时间 <= DEBOUNCE_MS，视为抖动，不产生任何事件 */
}

/***************************************************************
 * Name:   void key_scan(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V2.1
 * Description: 按键扫描函数（周期性调用）。检测所有按键的状态变化，产生相应的按键事件
 * 【状态机逻辑】
 *                    ┌──────────────────────────────┐
 *                    │        按键释放状态           │
 *                    │       (s_last[i] = 0)        │
 *                    └──────────┬───────────────────┘
 *                               │ 检测到按下(key=1)
 *                               ↓
 *                    ┌──────────────────────────────┐
 *                    │        按键按下状态           │
 *                    │  记录press_tick, s_last=1    │
 *                    │  特殊按键立即触发LONG事件     │
 *                    └──────────┬───────────────────┘
 *                               │
 *           ┌───────────────────┼───────────────────┐
 *           │ 持续按住>=1000ms  │                   │ 检测到释放(key=0)
 *           ↓                   │                   ↓
 *    ┌──────────────┐           │         ┌──────────────────┐
 *    │ 触发LONG事件  │           │         │ 调用key_release()│
 *    │ (持续触发)    │           │         │  判定事件类型     │
 *    └──────────────┘           │         └──────────────────┘
 *                               │
 ***************************************************************/
void key_scan(void)
{
	/* 静态数组：保存上一次扫描时各按键的状态，用于边沿检测 */
	static uint8_t s_last[KEY_NUM] = {0};
	/* 获取当前系统时间戳(ms) */
	uint32_t now = HAL_GetTick();

	/* 遍历所有按键 */
	for (uint8_t i = 0; i < KEY_NUM; i++)
	{
		/* 读取当前按键的物理状态 (0:释放, 1:按下，取决于硬件设计) */
		uint8_t key = key_read(i);
		/* 边沿检测：状态发生变化 */
		if (key != s_last[i])
		{
			/* 特殊按键(Clean/Thumb)：按下瞬间立即触发LONG事件*/
			if (g_key_handlers[i].special_key && key)
			{
				g_key[i].evt = KEY_EVT_LONG;
			}

			/* 任何按键动作都唤醒UI（用于屏保/休眠唤醒） */
			g_motor.ui_wake_up = true;

			/* 更新按键历史状态 */
			s_last[i] = key;

			/* 根据当前状态处理：
				key=1(按下) → 记录按下时间戳
				key=0(释放) → 调用释放处理函数判定事件 */
			key ? (g_key[i].press_tick = now) : key_release(i, now);
		}
		/* 电平检测：按键持续按下且超过长按阈值 */
		else if (key && (now - g_key[i].press_tick >= LONG_PRESS_MS))
		{
			/* 触发长按事件（会持续触发，直到松开）
			 * 注意：这里每次扫描都会设置LONG事件，配合key_process实现持续响应 */
			g_key[i].evt = KEY_EVT_LONG;
		}
		/* else: 状态无变化且未达到长按条件，不产生事件 */
	}
}

/***************************************************************
 * Name:   void key_process(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V2.1
 * Description: 按键事件处理函数（表驱动方式）
 *
 * 【功能说明】
 * 遍历所有按键，根据事件类型调用对应的处理函数
 *
 * 【表驱动优势】
 * 1. 新增按键只需修改g_key_handlers表，无需修改本函数
 * 2. 代码量少，易于维护
 * 3. 运行时通过函数指针直接调用，效率高
 *
 * 【事件类型与处理函数映射】
 * ┌─────────────────┬────────────────────────────────┐
 * │    事件类型      │         处理函数               │
 * ├─────────────────┼────────────────────────────────┤
 * │ KEY_EVT_SINGLE  │ g_key_handlers[i].single()     │
 * │ KEY_EVT_DOUBLE  │ g_key_handlers[i].double_click()│
 * │ KEY_EVT_LONG    │ g_key_handlers[i].long_press() │
 * │ KEY_EVT_RELEASE │ g_key_handlers[i].release()    │
 * │ KEY_EVT_NONE    │ 不处理                         │
 * └─────────────────┴────────────────────────────────┘
 ***************************************************************/
void key_process(void)
{
	/* 遍历所有按键 */
	for (uint8_t i = 0; i < KEY_NUM; i++)
	{
		/* 根据事件类型，通过函数指针调用对应的处理函数 */
		switch (g_key[i].evt)
		{
			case KEY_EVT_SINGLE: /* 单击事件 */
			{
				g_key_handlers[i].single();
				break;
			}
			case KEY_EVT_DOUBLE: /* 双击事件 */
			{
				g_key_handlers[i].double_click();
				break;
			}
			case KEY_EVT_LONG: /* 长按事件（持续触发） */
			{
				g_key_handlers[i].long_press();
				break;
			}
			case KEY_EVT_RELEASE: /* 释放事件 */
			{
				g_key_handlers[i].release();
				break;
			}
			default:break; /* KEY_EVT_NONE: 无事件，不处理 */
		}
		/* 事件处理完成后，清除事件标志，避免重复处理 */
		g_key[i].evt = KEY_EVT_NONE;
	}
}

/***************************************************************
 * Name:   void key_func(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V2.1
 * Description: 按键功能处理函数
 ***************************************************************/
void key_func(void)
{
	key_scan();
	key_process();
}

/*********************************************************************************
**                            End of File
*********************************************************************************/

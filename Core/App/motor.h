/***************************************************************
 * FileName    : motor.c
 * Description : 电机功能处理
 * Version     : V1.0
 * Author      : mw
 * Date        : 20251204
 * History     :
 **************************************************************/
#ifndef _MOTOR_FUNC_H_
#define _MOTOR_FUNC_H_
#include "includes.h"

#define MININTERVER 1.37
#define PULSWIDTH 3 // 脉冲宽度，单位0.5us

#define MOT_ELZ_ENA 1100 // 弹性比例区划分
#define JOY_DEADZONE 3	 // 摇杆静止死区阈值(ADC LSB), 抑制ADC噪声导致的电机抖动

#define MOTOR_SCL 10						 // 电机细分数 每步对应的微米数  0.1um/step
#define MOTOR_STEP 50						 // 电机细分数 每步对应的微米数  0.02um/step
#define MOTOR_RATIO 8000				 // 匀速 速度倍速关系
#define MOTOR_SPRING_RATIO 8		 // 弹性区 速度倍速关系
#define MOTOR_SPRING_Z_RATIO 400 // z轴速度倍速关系

#define MOTOR_IDX 1 // 电机X
#define MOTOR_IDY 2 // 电机Y
#define MOTOR_IDZ 3 // 电机Z

#define DRV_ENALBE 0	// 驱动使能
#define DRV_DISABLE 1 // 驱动失能

#define CW 0	// 回零方向
#define CCW 1 // 端点方向

#define MOTOR_SEND_NUM 1000										 // 电机发送数据量
#define MOTOR_SEND_NUM_BUFF MOTOR_SEND_NUM + 1 // 电机发送数据量

#define SEND_BUSY 1
#define SEND_IDLE 0

#define LEFTHAND 0
#define RIGHTHAND 1

#define ORG_NULL 0	// 没有进入边界
#define ORG_ACCEL 1 // 加速
#define ORG_IN 2		// 进入边界
#define ORG_INREV 3 // 准备反向

#define RUN_NULL 0	// 没有运动
#define RUN_ACCEL 1 // 加速
#define RUN_RUN 2		// 运行
#define RUN_DECEL 3 // 减速

#define POSLIMITE 3
#define NEGLIMITE 2

// #define MAX_DEFAULT_Z_POS  1000000
// #define MAX_DEFAULT_X_POS  1000000

#define MAX_DEFAULT_Z_POS 3000000
#define MAX_DEFAULT_X_POS 3000000

/* pos位置保存数据 */
typedef struct
{
	int8_t enable; // 使能标志
	int32_t x_pos; // x轴位置
	int32_t y_pos; // y轴位置
	int32_t z_pos; // z轴位置
} pos_param_t;

/* 在哪个点位 */
typedef enum
{
	NONE = 0,	 // 无动作
	POS1,			 // POS1
	POS2,			 // POS2
	POS3,			 // POS3
	HOME,			 // HOME
	HOME_BACK, // 返回回零点
} pos_flag_t;

/* 点位状态 */
typedef enum
{
	NONE_ARRIVED = 0, // 不在位
	RUNNING,					// 运行中
	ARRIVED,					// 在位
} pos_status_t;

/* 位置状态结构体 */
typedef struct
{
	pos_flag_t flag;		 // 在哪个点位
	pos_status_t status; // 点位状态
} pos_state_t;

// 档位状态
typedef enum
{
	COARSE = 0, // 粗调档
	FINE,				// 细调档
	X_FINE,			// 精调档
} gear_t;

typedef struct
{
	uint8_t dir;
	uint16_t puls;
	int16_t leave_puls;
} every_sample_t;

typedef struct
{
	uint8_t dir;
	int32_t remain_puls;
} leave_info_t;

typedef struct
{
	uint16_t left_right_hand; // 左右手模式
	uint16_t return_speed;		// 回零速度
	uint16_t page;						// 页面
	uint16_t y_off;						// y轴禁止
	int32_t z_limit;					// z轴限制
	uint16_t y_upper;					// y轴上限
	uint16_t y_low;						// y轴下限
	uint16_t x_left;					// x轴左限
	uint16_t x_right;					// x轴右限
	uint16_t coarse;					// 粗调弹性速度设置
	uint16_t fine;						// 细调弹性速度设置
	uint16_t xfine;						// 精调弹性速度设置
	uint16_t coarse_z;				// 粗调 Z 慢动速度设置
	uint16_t fine_z;					// 细调 Z 慢动速度设置
	uint16_t xfine_z;					// 精调 Z 慢动速度设置

	uint16_t coarse_work; // 粗调工作范围
	uint16_t fine_work;		// 细调工作范围
	uint16_t xfine_work;	// 精调工作范围
	uint16_t work_range;	// 当前选中移动工作范围
	gear_t gear_status;		// 档位状态

	uint8_t control_release_flag; // 控制释放标志位
	uint8_t clean_needle_flag;		// 洗针标志位
	uint8_t ui_wake_up;						// 屏幕唤醒标志位
	uint8_t y_off_flag;						// y轴禁止切换标志位
	uint8_t kalman_count;					// 卡尔曼滤波计数
	uint8_t joy_key_press;				// 记录JoyKeyPress的情况
	int16_t z_puls_number;				// 记录Z编码器的结果的
	uint8_t if_tim7_start_up;			// 判定是否已经启动时钟7
	uint16_t x_init;							// x轴摇杆初始化数据
	uint16_t y_init;							// y轴摇杆初始化数据
	pos_state_t pos_state;				// 位置状态（包含flag和status）
	uint8_t pos_status_last;			// 上一次的位置状态
} motor_t;
extern motor_t g_motor;

typedef struct
{
	addata_t pop_data;						 // 这个是从缓冲区弹出来的数据发送的时候的一个承载
	deque_t *p_deque;							 // 对应每个队列自己的数据区
	leave_info_t leave_puls;			 // 记录了上一次没有跑完的脉冲
	every_sample_t sample_backbuf; // 上一次的记录的数据
	uint8_t send_state;						 // busy或者Ready
	int16_t last_ad_pos;					 // 上一次的AD采样坐标位置
	float puls_rate;							 // 每个轴的脉冲比例倍数,这个根据 (wWorkArea/SAMPLEAREA)/(1000/SUBDIV)
	uint8_t temp_dir;							 // 记录当前计算的方向
	float last_puls_number;
	uint8_t id;
	uint8_t is_start_up;	 // 是否是启动状态
	uint8_t limite_status; // 记录是否到达限制的状态参数
	uint32_t max_pos;			 // 最大位置
	int32_t dist;					 // 移动的脉冲距离
	int32_t pos;					 // 当前位置
	uint16_t back_count;
	uint16_t gen_data_buf[MOTOR_SEND_NUM_BUFF]; // 计算当前的发送数据
	float last_intervert;												// 用于数据缓冲的判断,记录上一次数据的平均时间间隔
	float target_intervert;											// 目标运行速度 1000个发送脉冲的时间间隔发送脉冲个数
	uint32_t channel;
	uint16_t start_and_stop_intervert;
	uint16_t move_puls;		// 记录本次采样记录的移动的原始距离
	uint8_t org_state;		// 当前的org状态 运行边界， 重新进入边界
	uint8_t run_state;		// 运行状态：启动，运行，减速，停止
	uint16_t buf_pos_ext; // buf扩展位置

} motor_xyz_t;
extern motor_xyz_t g_motor_x, g_motor_y, g_motor_z;

uint8_t check_area(uint16_t x, uint16_t y);
void motor_init(void);
void tim7_upreset_callback(TIM_HandleTypeDef *p_htim);

void motor_go_home_init(void);
void send_out_data(motor_xyz_t *p_motor, TIM_HandleTypeDef *htim, uint32_t channel);
uint8_t do_continue_move(uint8_t dir, motor_xyz_t *p_motor);
void switch_go_home(void);
void switch_goto_position(motor_xyz_t *p_motor, uint32_t target_position);
uint8_t get_timer7_start_up_flag(void);
void pos_place_detection(void);
#endif

/*****************************************************************************
**                            End of File
******************************************************************************/

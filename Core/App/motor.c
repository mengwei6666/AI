/***************************************************************
 * FileName    : motor.c
 * Description : 电机功能处理
 * Version     : V1.0
 * Author      : mw
 * Date        : 20251204
 * History     :
 **************************************************************/
#include "includes.h"
motor_t g_motor;
motor_xyz_t g_motor_x, g_motor_y, g_motor_z;

static deque_t g_deque_for_motor_x, g_deque_for_motor_y, g_deque_for_motor_z;

/***************************************************************
 * Name:   static uint8_t is_pos_arrived(int32_t target_x, int32_t target_y, int32_t target_z)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:pos在位标志检测
 ***************************************************************/
static uint8_t is_pos_arrived(int32_t target_x, int32_t target_y, int32_t target_z)
{
	return (abs(g_motor_x.pos - target_x) < 200 && abs(g_motor_y.pos - target_y) < 200 && abs(g_motor_z.pos - target_z) < 200);
}

/***************************************************************
 * Name:   void pos_process(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:pos在位标志检测进程
 ***************************************************************/
void pos_process(void)
{
	/*在RUNNING状态下检测是否到达*/
	if (g_motor.pos_state.status == RUNNING)
	{
		switch (g_motor.pos_state.flag)
		{
		case POS1:
		{
			if (g_motor.z_limit != 0 && (g_param.pos1.z_pos > (g_motor.z_limit * MOTOR_STEP)))
			{
				if (is_pos_arrived(g_param.pos1.x_pos, g_param.pos1.y_pos, g_motor.z_limit * MOTOR_STEP))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			else
			{
				if (is_pos_arrived(g_param.pos1.x_pos, g_param.pos1.y_pos, g_param.pos1.z_pos))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			break;
		}
		case POS2:
		{
			if (g_motor.z_limit != 0 && (g_param.pos2.z_pos > (g_motor.z_limit * MOTOR_STEP)))
			{
				if (is_pos_arrived(g_param.pos2.x_pos, g_param.pos2.y_pos, g_motor.z_limit * MOTOR_STEP))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			else
			{
				if (is_pos_arrived(g_param.pos2.x_pos, g_param.pos2.y_pos, g_param.pos2.z_pos))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			break;
		}
		case POS3:
		{
			if (g_motor.z_limit != 0 && (g_param.pos3.z_pos > (g_motor.z_limit * MOTOR_STEP)))
			{
				if (is_pos_arrived(g_param.pos3.x_pos, g_param.pos3.y_pos, g_motor.z_limit * MOTOR_STEP))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			else
			{
				if (is_pos_arrived(g_param.pos3.x_pos, g_param.pos3.y_pos, g_param.pos3.z_pos))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			break;
		}
		case HOME_BACK:
		{
			if (g_motor.z_limit != 0 && (g_param.home.z_pos > (g_motor.z_limit * MOTOR_STEP)))
			{
				if (is_pos_arrived(g_param.home.x_pos, g_param.home.y_pos, g_motor.z_limit * MOTOR_STEP))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			else
			{
				if (is_pos_arrived(g_param.home.x_pos, g_param.home.y_pos, g_param.home.z_pos))
				{
					g_motor.pos_state.status = ARRIVED;
				}
			}
			break;
		}
		case HOME:
		{
			if (g_motor_x.pos == 0 && g_motor_y.pos == 0 && g_motor_z.pos == 0)
			{
				g_motor.pos_state.status = ARRIVED;
			}
			break;
		}
		default:
			break;
		}
	}
	else if (g_motor.pos_state.status == ARRIVED) // 运动停止后判断是否在位或者不在位 //考虑到同时到位情况
	{
		if (is_pos_arrived(g_param.pos1.x_pos, g_param.pos1.y_pos, g_param.pos1.z_pos))
		{
		}
		else if (is_pos_arrived(g_param.pos2.x_pos, g_param.pos2.y_pos, g_param.pos2.z_pos))
		{
		}
		else if (is_pos_arrived(g_param.pos3.x_pos, g_param.pos3.y_pos, g_param.pos3.z_pos))
		{
		}
		else if (is_pos_arrived(g_param.home.x_pos, g_param.home.y_pos, g_param.home.z_pos))
		{
		}
		else if (g_motor_x.pos == 0 && g_motor_y.pos == 0 && g_motor_z.pos == 0)
		{
		}
		else
		{
			g_motor.pos_state.flag = NONE;
			g_motor.pos_state.status = NONE_ARRIVED;
		}
	}
	else if (g_motor.pos_state.status == NONE_ARRIVED)
	{
		if (is_pos_arrived(g_param.pos1.x_pos, g_param.pos1.y_pos, g_param.pos1.z_pos) & g_param.pos1.enable != 0)
		{
			g_motor.pos_state.flag = POS1;
			g_motor.pos_state.status = ARRIVED;
		}
		else if (is_pos_arrived(g_param.pos2.x_pos, g_param.pos2.y_pos, g_param.pos2.z_pos) & g_param.pos2.enable != 0)
		{
			g_motor.pos_state.flag = POS2;
			g_motor.pos_state.status = ARRIVED;
		}
		else if (is_pos_arrived(g_param.pos3.x_pos, g_param.pos3.y_pos, g_param.pos3.z_pos) & g_param.pos3.enable != 0)
		{
			g_motor.pos_state.flag = POS3;
			g_motor.pos_state.status = ARRIVED;
		}
		else if (is_pos_arrived(g_param.home.x_pos, g_param.home.y_pos, g_param.home.z_pos) & g_param.home.enable != 0)
		{
			g_motor.pos_state.flag = HOME_BACK;
			g_motor.pos_state.status = ARRIVED;
		}
		else if (g_motor_x.pos == 0 && g_motor_y.pos == 0 && g_motor_z.pos == 0)
		{
			g_motor.pos_state.flag = HOME;
			g_motor.pos_state.status = ARRIVED;
		}
		else
		{
			g_motor.pos_state.flag = NONE;
			g_motor.pos_state.status = NONE_ARRIVED;
		}
	}
}
/***************************************************************
 * Name:   void pos_func(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.1
 * Description:pos位置检测处理
 ***************************************************************/
void pos_func(void)
{
	pos_process();
}

/***************************************************************
 * Name:   void movement_range(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.1
 * Description:获取移动范围
 ***************************************************************/
uint16_t movement_range(void)
{
	switch (g_motor.gear_status) // switch通常比if-else快
	{
	case COARSE:
		return g_motor.coarse_work;
	case FINE:
		return g_motor.fine_work;
	case X_FINE:
		return g_motor.xfine_work;
	default:
		return 0;
	}
}

/***************************************************************
 * Name:   void motor_go_home_init(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.1
 * Description:回零初始化
 ***************************************************************/
void motor_go_home_init(void)
{
	g_motor.pos_state.flag = HOME;
	g_motor.pos_state.status = RUNNING;
	/*4 ==  1000um/s 当前 一个脉冲5us 1000个5ms*/
	g_motor_x.target_intervert = (float)(MOTOR_RATIO / g_motor.return_speed); // 1000个  发送  g_motor.return_speed / 4
	g_motor_y.target_intervert = (float)(MOTOR_RATIO / g_motor.return_speed);
	g_motor_z.target_intervert = (float)(MOTOR_RATIO / g_motor.return_speed);
	printf("motor_go_home_init: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

	g_motor_x.target_intervert = 1;
	g_motor_y.target_intervert = 1;
	g_motor_z.target_intervert = 1;
	if (g_motor_x.target_intervert <= 2)
	{
		g_motor_x.target_intervert = 2;
	}
	if (g_motor_y.target_intervert <= 2)
	{
		g_motor_y.target_intervert = 2;
	}
	if (g_motor_z.target_intervert <= 2)
	{
		g_motor_z.target_intervert = 2;
	}
	switch_go_home();
}
/***************************************************************
 * Name:   uint8_t check_area(uint16_t x, uint16_t y)
 * Input : x：x轴数据 y:y轴数据
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:判断摇杆控制区
 ***************************************************************/
uint8_t check_area(uint16_t x, uint16_t y)
{
	int dx = x - g_motor.x_init;
	int dy = y - g_motor.y_init;

	int r = sqrt(dx * dx + dy * dy);
	// printf("r = %d\r\n",r);
	if (r > MOT_ELZ_ENA)
	{
		return FALSE;
	}

	return TRUE;
}

/***************************************************************
 * Name:   void send_out_puls(motor_xyz_t *p_motor)
 * Input : p_motor：电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:发送某个电机对象的执行数据到DMA
 ***************************************************************/
void send_out_puls(motor_xyz_t *p_motor)
{
	addata_t data;
	if (p_motor->send_state == SEND_IDLE)
	{
		if (p_motor->id == MOTOR_IDX)
		{
			(p_motor->temp_dir == 1) ? DIR_X(CW) : DIR_X(CCW);
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			(p_motor->temp_dir == 1) ? DIR_Y(CW) : DIR_Y(CCW);
		}
		else if (p_motor->id == MOTOR_IDZ)
		{
			(p_motor->temp_dir == 1) ? DIR_Z(CW) : DIR_Z(CCW);
		}
		// printf("s %d\r\n", p_motor->id);
		HAL_TIM_PWM_Start_DMA(&htim4, p_motor->channel, (uint32_t *)p_motor->gen_data_buf, MOTOR_SEND_NUM + 1);
		p_motor->send_state = SEND_BUSY;
	}
	else if (!is_queue_full(p_motor->p_deque)) // 目前正在发送数据,同时队列满
	{
		data.dir = p_motor->temp_dir;
		memcpy(data.puls_buf, p_motor->gen_data_buf, sizeof(data.puls_buf));
		push_data(p_motor->p_deque, &data);
	}
	else // 缓冲区满了
	{
		reback_count(p_motor);
		if (get_timer7_start_up_flag()) // 时钟7打开的状态下
		{
			if (p_motor->org_state == ORG_NULL)
			{																					// 不在回0状态
				if (p_motor->run_state != RUN_NULL)			// 处于运行状态
					p_motor->dist += p_motor->back_count; // 补偿距离
			}
		}
	}
}

/***************************************************************
 * Name:   void reback_count(motor_xyz_t *p_motor)
 * Input : p_motor：电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:脉冲限幅
 ***************************************************************/
void reback_count(motor_xyz_t *p_motor)
{
	if (p_motor->temp_dir)
	{
		p_motor->pos += p_motor->back_count;
		if (p_motor->pos > p_motor->max_pos)
		{
			p_motor->pos = p_motor->max_pos;
		}
	}
	else
	{
		p_motor->pos -= p_motor->back_count;
		if (p_motor->pos < 0)
		{
			p_motor->pos = 0;
		}
	}
}
/***************************************************************
 * Name:   void HAL_TIM_PWM_Abord_DMA(TIM_HandleTypeDef *p_htim,uint32_t channel)
 * Input : p_htim：PWM时钟  channel：PWM通道
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:脉冲限幅
 ***************************************************************/
void HAL_TIM_PWM_Abord_DMA(TIM_HandleTypeDef *p_htim, uint32_t channel)
{
	switch (channel)
	{
	case TIM_CHANNEL_1:
	{
		/* Disable the TIM Capture/Compare 1 DMA request */
		__HAL_TIM_DISABLE_DMA(p_htim, TIM_DMA_CC1);
		(void)HAL_DMA_Abort_IT(p_htim->hdma[TIM_DMA_ID_CC1]);
		break;
	}

	case TIM_CHANNEL_2:
	{
		/* Disable the TIM Capture/Compare 2 DMA request */
		__HAL_TIM_DISABLE_DMA(p_htim, TIM_DMA_CC2);
		(void)HAL_DMA_Abort_IT(p_htim->hdma[TIM_DMA_ID_CC2]);
		break;
	}

	case TIM_CHANNEL_3:
	{
		/* Disable the TIM Capture/Compare 3 DMA request */
		__HAL_TIM_DISABLE_DMA(p_htim, TIM_DMA_CC3);
		(void)HAL_DMA_Abort_IT(p_htim->hdma[TIM_DMA_ID_CC3]);
		break;
	}
	}
}

/***************************************************************
 * Name:   void send_out_data(motor_xyz_t *p_motor,TIM_HandleTypeDef *p_htim, uint32_t channel)
 * Input : p_motor：电机对象 p_htim：PWM时钟  channel：PWM通道
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:将某个电机对象的数据,发动到某个时钟的对应PWM通道上
 ***************************************************************/
void send_out_data(motor_xyz_t *p_motor, TIM_HandleTypeDef *p_htim, uint32_t channel)
{
	HAL_TIM_PWM_Abord_DMA(p_htim, channel);
	if (!is_queue_empty(p_motor->p_deque))
	{
		addata_t *p_data = pop_data_index(p_motor->p_deque);
		if (p_motor->id == MOTOR_IDX)
		{
			(p_data->dir == 1) ? DIR_X(CW) : DIR_X(CCW);
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			(p_data->dir == 1) ? DIR_Y(CW) : DIR_Y(CCW);
		}
		else if (p_motor->id == MOTOR_IDZ)
		{
			(p_data->dir == 1) ? DIR_Z(CW) : DIR_Z(CCW);
		}
		// printf("p %d\r\n", p_motor->id);
		HAL_TIM_PWM_Start_DMA(&htim4, p_motor->channel, (uint32_t *)p_data->puls_buf, MOTOR_SEND_NUM + 1);
		p_motor->send_state = SEND_BUSY;
	}
	else
	{
		p_motor->send_state = SEND_IDLE; // 全部数据发送完成
	}
}

/***************************************************************
 * Name:   uint8_t get_direction(uint32_t new_data, uint32_t old_data, motor_xyz_t *p_motor)
 * Input : 本次的数据,上一次的数据,具体的电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:根据新数据和旧数据的比对，判定电机的移动方向，但是需要判定是不是X电机，从而执行左右手判定
 ***************************************************************/
uint8_t get_direction(uint32_t new_data, uint32_t old_data, motor_xyz_t *p_motor)
{
	uint8_t dir = 0;

	if (new_data < old_data)
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (g_motor.left_right_hand == RIGHTHAND)
			{
				dir = 0;
			}
			else
			{
				dir = 1;
			}
		}
		else
		{
			dir = 0;
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (g_motor.left_right_hand == RIGHTHAND)
			{
				dir = 1;
			}
			else
			{
				dir = 0;
			}
		}
		else
		{
			dir = 1;
		}
	}
	return dir;
}

/***************************************************************
 * Name:   uint8_t get_bound_direction(uint8_t motor_dir, motor_xyz_t *p_motor)
 * Input :电机方向，电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:判断电机对象
 ***************************************************************/
uint8_t get_bound_direction(uint8_t motor_dir, motor_xyz_t *p_motor)
{
	uint8_t dir = 0;
	if (motor_dir == 0)
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (g_motor.left_right_hand == RIGHTHAND)
			{
				dir = 1;
			}
			else
			{
				dir = 0;
			}
		}
		else
		{
			dir = 1;
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (g_motor.left_right_hand == RIGHTHAND)
			{
				dir = 0;
			}
			else
			{
				dir = 1;
			}
		}
		else
		{
			dir = 0;
		}
	}
	return dir;
}

/***************************************************************
 * Name:   uint8_t axies_handle_in_fine(uint16_t sample, motor_xyz_t *p_motor)
 * Input : 本次采样的数据, 电机对象
 * Output: void
 * Return:  是否准备执行移动 TRUE = 进行移动   FALSE = 不移动
 * Author: mw
 * Revise: V1.0
 * Description:对某个电机获取了最新的采样值以后,判定电机移动的方向的移动的脉冲信息,Fine和Coarse进行了区分
 ***************************************************************/
uint8_t axies_handle_in_fine(uint16_t sample, motor_xyz_t *p_motor)
{
	uint16_t sample_puls_number = 0;
	uint32_t puls_number = 0;
	uint16_t dir;
	float temp_puls = 0;
	uint16_t temp_count;
	uint16_t start_puls;
	float inter_vert = 0;
	float fpos = 0;
	uint16_t pos = 0;
	uint16_t i;

	sample_puls_number = abs(sample - p_motor->last_ad_pos);

	if (p_motor->id == MOTOR_IDX)
	{
		p_motor->puls_rate = ((float)(g_motor.work_range) / (float)(g_motor.x_right - g_motor.x_left)) * MOTOR_STEP;
	}
	if (p_motor->id == MOTOR_IDY)
	{
		p_motor->puls_rate = ((float)(g_motor.work_range) / (float)(g_motor.y_upper - g_motor.y_low)) * MOTOR_STEP;
	}

	/* 死区过滤：摇杆静止时ADC噪声在±1~2 LSB跳动，
		 若不清除残留状态会通过leave_puls/sample_backbuf持续产生微量脉冲导致电机抖动 */
	if (sample_puls_number <= JOY_DEADZONE)
	{
		p_motor->leave_puls.remain_puls = 0;
		p_motor->sample_backbuf.puls = 0;
		p_motor->last_puls_number = 0;
		return FALSE;
	}

	// sample_puls_number > JOY_DEADZONE，摇杆有明确移动
	{
		// printf("sample_puls_number = %d\r\n", sample_puls_number);

		g_motor.ui_wake_up = true;
		dir = get_direction(sample, p_motor->last_ad_pos, p_motor); // 判断新数据和上一次数据是否同向
		// printf("p_motor->leave_puls.remain_puls = %d\r\n", p_motor->leave_puls.remain_puls)
		if (p_motor->leave_puls.remain_puls > 0) // 还有剩余脉冲
		{
			p_motor->is_start_up = FALSE;
			if (dir == p_motor->leave_puls.dir) // 同方向
			{
				puls_number = sample_puls_number * p_motor->puls_rate + p_motor->leave_puls.remain_puls; // 换算成正式要移动的脉冲
				p_motor->leave_puls.remain_puls = 0;																										 // 重新计数
				p_motor->last_ad_pos = sample;
				// printf("#1 puls_number %d\r\n", puls_number);
			}
			else // 反方向,而且剩余脉冲还不少,那么不更新坐标，继续当前脉冲和方向
			{
				puls_number = p_motor->leave_puls.remain_puls;
				dir = p_motor->leave_puls.dir; // 这个时候，我不更新历史坐标了
			}
		}
		else // 没有历史脉冲
		{
			// printf("dir=%d %d\r\n", dir, p_motor->leave_puls.dir);
			if (dir == p_motor->leave_puls.dir) // 同方向,那么合并脉冲
			{
				temp_puls = (sample_puls_number + p_motor->sample_backbuf.puls) / 2;
				temp_count = ceil(temp_puls);									 // 取上整
				puls_number = temp_count * p_motor->puls_rate; // 换算成正式要移动的脉冲
				start_puls = temp_count * 9;
				p_motor->is_start_up = TRUE;
				p_motor->sample_backbuf.puls = sample_puls_number;
				if (puls_number > 0)
				{
					p_motor->leave_puls.remain_puls = 0; // 重新计数
					p_motor->last_ad_pos = sample;
				}
			}
			else // 反方向而且脉冲很少,那么丢弃这几个脉冲,同时反向了,重新计脉冲数
			{
				p_motor->sample_backbuf.puls = 0;
				puls_number = sample_puls_number * p_motor->puls_rate; // 计算获得新的脉冲个数
				p_motor->is_start_up = TRUE;
				if (puls_number > 0)
				{
					p_motor->leave_puls.remain_puls = 0; // 重新计数
					p_motor->last_ad_pos = sample;
				}
			}
		}
	}

	if (dir == 0) // 正向移动
	{
		if (p_motor->id == MOTOR_IDX)
		{
			// printf("CCWLS_X=%d\r\n", CCWLS_X);
			if (CCWLS_X)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = POSLIMITE; // 正限位
				return FALSE;
			}
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			if (CCWLS_Y)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = POSLIMITE; // 正限位
				return FALSE;
			}
		}
		if (p_motor->max_pos <= p_motor->pos) // 超过界了
		{
			p_motor->leave_puls.remain_puls = 0;
			p_motor->limite_status = POSLIMITE; // 正限位
			return FALSE;
		}
		else if (p_motor->max_pos < p_motor->pos + puls_number)
		{
			puls_number = p_motor->max_pos - p_motor->pos; // 设置边界
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDX)
		{
			// printf("CWLS_X=%d\r\n", CWLS_X);
			if (CWLS_X)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = NEGLIMITE; // 负限位
				return FALSE;
			}
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			if (CWLS_Y)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = NEGLIMITE; // 负限位
				return FALSE;
			}
		}
		if (p_motor->pos <= 0)
		{
			p_motor->leave_puls.remain_puls = 0;
			p_motor->limite_status = NEGLIMITE; // 负限位
			return FALSE;
		}
		else if (p_motor->pos < (int32_t)puls_number) // 修复：使用有符号比较，防止pos变负
		{
			puls_number = p_motor->pos; // 设置边界
		}
	}
	p_motor->limite_status = 0; // 运行中
	// if(p_motor->id == MOTOR_IDX)
	// {
	// 	printf("puls_number %d %d %d %d\r\n", dir, puls_number, p_motor->pos, g_joy.x);
	// }

	if (puls_number > 0)
	{
		uint32_t onetime; // 本轮实际发送的脉冲数（分批）

		p_motor->back_count = 0; // 防止本轮计数回滚
		memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));

		/* ---- 脉冲分批发送：避免单次过载，改善运动平滑性 ---- */
		if (puls_number > 300)
		{
			onetime = puls_number / 3;
		}
		else if (puls_number > 50)
		{
			onetime = puls_number / 2;
		}
		else
		{
			onetime = puls_number;
		}

		inter_vert = (float)(MOTOR_SEND_NUM) / (float)(onetime); // 用分批后的脉冲数计算目标速度
		if (inter_vert <= MININTERVER)
		{
			inter_vert = MININTERVER;
		}

		/* ---- 梯形速度平滑：last_intervert 逐步趋近 inter_vert ---- */
		if (p_motor->is_start_up == TRUE)
		{
			p_motor->last_intervert = inter_vert;
			if (p_motor->last_intervert < 7)
			{
				p_motor->last_intervert = 7;
			}
		}
		else
		{
			if (p_motor->last_intervert > inter_vert) // 需要加速（间距缩小）
			{
				if (p_motor->last_intervert - inter_vert > 2)
				{
					p_motor->last_intervert -= 2;
				}
				else
				{
					p_motor->last_intervert -= 1;
				}
				if (p_motor->last_intervert < inter_vert)
				{
					p_motor->last_intervert = inter_vert;
				}
			}
			else if (p_motor->last_intervert < inter_vert) // 需要减速（间距增大）
			{
				if (inter_vert - p_motor->last_intervert > 2)
				{
					p_motor->last_intervert += 2;
				}
				else
				{
					p_motor->last_intervert += 1;
				}
				if (p_motor->last_intervert > inter_vert)
				{
					p_motor->last_intervert = inter_vert;
				}
			}
		}

		pos = fpos = 0;								// 设置起始位置
		for (i = 0; i < onetime; i++) // 用 onetime 而非 puls_number
		{
			p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据一个脉冲格子
			// 根据方向进行速度调节
			fpos += p_motor->last_intervert;
			pos = fpos;
			if (dir == 1)
			{
				p_motor->pos--;
			}
			else
			{
				p_motor->pos++;
			}
			p_motor->back_count++;
			if (pos > MOTOR_SEND_NUM - 1)
				break;
		}
		// 更新剩余脉冲和方向（总脉冲 - 已发送 = 剩余）
		p_motor->leave_puls.remain_puls = puls_number - (i + 1);
		if (p_motor->leave_puls.remain_puls < 0)
		{
			p_motor->leave_puls.remain_puls = 0;
		}
		else if (p_motor->leave_puls.remain_puls > 3000) // 加快尾部收敛
		{
			p_motor->leave_puls.remain_puls = 3000;
		}
		p_motor->leave_puls.dir = dir;
		p_motor->temp_dir = dir;
		p_motor->last_puls_number = (i + 1);
		return TRUE;
	}
	return FALSE;
}

/***************************************************************
 * Name:   uint8_t do_continue_move(uint8_t motor_dir, motor_xyz_t *p_motor)
 * Input : 电机方向，电机对象
 * Output: void
 * Return: 返回执行成功标志
 * Author: mw
 * Revise: V1.0
 * Description: 独立针对x y轴运动进行的算法处理
 ***************************************************************/
uint8_t do_continue_move(uint8_t motor_dir, motor_xyz_t *p_motor)
{
	uint16_t sample = 0;
	uint16_t sample_puls_number = 0;
	uint16_t puls_number = 0;
	uint16_t temp_count;
	uint16_t dir;
	uint16_t i;
	uint16_t pos;

	float temp_puls;
	float inter_vert;
	float fpos = 0;

	if (motor_dir == 0)
	{
		if (p_motor->id == MOTOR_IDX)
		{
			sample = g_motor.x_right;
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			sample = g_motor.y_low;
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDX)
		{
			sample = g_motor.x_left;
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			sample = g_motor.y_upper;
		}
	}

	if (g_motor.gear_status == COARSE)
	{
		sample_puls_number = g_motor.coarse / MOTOR_SPRING_RATIO;
		p_motor->puls_rate = 1;
	}
	else if (g_motor.gear_status == FINE)
	{
		sample_puls_number = g_motor.fine / MOTOR_SPRING_RATIO;
		p_motor->puls_rate = 1;
	}
	else if (g_motor.gear_status == X_FINE)
	{
		sample_puls_number = g_motor.xfine / MOTOR_SPRING_RATIO;
		p_motor->puls_rate = 1;
	}
	else
	{
		sample_puls_number = 10;
	}

	// printf("number=%d\r\n", sample_puls_number);
	if (sample_puls_number < 2)
	{
		p_motor->move_puls = 0;
		// 数据没有变化
		if (p_motor->leave_puls.remain_puls > 0) // 目前有大量剩余脉冲
		{
			puls_number = p_motor->leave_puls.remain_puls;
			dir = p_motor->leave_puls.dir;
		}
		else if (p_motor->sample_backbuf.puls > 0)
		{
			temp_puls = p_motor->sample_backbuf.puls / 2;
			temp_count = ceil(temp_puls);									 // 取上整
			puls_number = temp_count * p_motor->puls_rate; // 换算成正式要移动的脉冲
			dir = p_motor->temp_dir;											 // 保持原来的方向不变
			p_motor->sample_backbuf.puls = 0;
		}
		else
		{
			p_motor->last_puls_number = 0;
			return FALSE;
		}
	}
	else if (sample_puls_number >= 2) // 本次采样结果大于2
	{
		g_motor.ui_wake_up = true;
		p_motor->move_puls = sample_puls_number;
		dir = get_bound_direction(motor_dir, p_motor);
		if (p_motor->leave_puls.remain_puls > 0) // 还有剩余脉冲
		{
			if (dir == p_motor->leave_puls.dir) // 同方向
			{
				puls_number = sample_puls_number + p_motor->leave_puls.remain_puls;
				p_motor->leave_puls.remain_puls = 0; // 重新计数
				p_motor->last_ad_pos = sample;
			}
			else // 反方向,而且剩余脉冲还不少,那么不更新坐标，继续当前脉冲和方向
			{
				puls_number = p_motor->leave_puls.remain_puls;
				dir = p_motor->leave_puls.dir; // 这个时候，我不更新历史坐标了
			}
		}
		else // 没有历史脉冲
		{
			if (dir == p_motor->leave_puls.dir) // 同方向,那么合并脉冲
			{
				temp_puls = (sample_puls_number + p_motor->sample_backbuf.puls) / 2;
				temp_count = ceil(temp_puls);									 // 取上整
				puls_number = temp_count * p_motor->puls_rate; // 换算成正式要移动的脉冲
				// 更新本次的取数据结果
				p_motor->sample_backbuf.puls = sample_puls_number;
				if (puls_number > 0)
				{
					p_motor->leave_puls.remain_puls = 0; // 重新计数
					p_motor->last_ad_pos = sample;
				}
			}
			else // 反方向而且脉冲很少,那么丢弃这几个脉冲,同时反向了,重新计脉冲数
			{
				p_motor->sample_backbuf.puls = 0;
				puls_number = sample_puls_number; // 计算获得新的脉冲个数
				if (puls_number > 0)
				{
					p_motor->last_ad_pos = sample;
					p_motor->leave_puls.remain_puls = 0; // 重新计数
				}
			}
		}
	}
	if (dir == 0) // 正向移动
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (CCWLS_X)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = POSLIMITE; // 正限位
				return FALSE;
			}
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			if (CCWLS_Y)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = POSLIMITE; // 正限位
				return FALSE;
			}
		}
		// printf("%d %d \r\n",p_motor->max_pos , p_motor->pos);
		if (p_motor->max_pos <= p_motor->pos) // 超过界了
		{
			p_motor->leave_puls.remain_puls = 0;
			p_motor->limite_status = POSLIMITE; // 正限位
			return FALSE;
		}
		else if (p_motor->max_pos < p_motor->pos + puls_number)
		{
			puls_number = p_motor->max_pos - p_motor->pos; // 设置边界
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDX)
		{
			if (CWLS_X)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = NEGLIMITE; // 负限位
				return FALSE;
			}
		}
		else if (p_motor->id == MOTOR_IDY)
		{
			if (CWLS_Y)
			{
				p_motor->leave_puls.remain_puls = 0;
				p_motor->limite_status = NEGLIMITE; // 负限位
				return FALSE;
			}
		}
		if (p_motor->pos <= 0)
		{
			p_motor->leave_puls.remain_puls = 0;
			p_motor->limite_status = NEGLIMITE; // 负限位
			return FALSE;
		}
		else if (p_motor->pos < (int32_t)puls_number) // 修复：使用有符号比较，防止pos变负
		{
			puls_number = p_motor->pos; // 设置边界
		}
	}
	p_motor->limite_status = 0; // 运行中
	// printf("%d\r\n",puls_number);
	if (puls_number > 0)
	{
		p_motor->back_count = 0; // 防止本轮计数回滚
		memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
		inter_vert = (float)(MOTOR_SEND_NUM) / (float)(puls_number); // 计算目标速度
		if (inter_vert <= MININTERVER)
		{
			inter_vert = MININTERVER;
		}
		p_motor->last_intervert = inter_vert;
		pos = fpos = 0; // 设置起始位置
		for (i = 0; i < puls_number; i++)
		{
			p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
			fpos += p_motor->last_intervert;
			pos = fpos;
			if (dir == 1)
			{
				p_motor->pos--;
			}
			else
			{
				p_motor->pos++;
			}
			p_motor->back_count++;
			if (pos > MOTOR_SEND_NUM - 1)
				break;
		}
		// 更新剩余脉冲和方向
		p_motor->leave_puls.remain_puls = puls_number - (i + 1); // 看还有多少个因为速度平滑没有处理完的脉冲
		if (p_motor->leave_puls.remain_puls < 0)
		{
			p_motor->leave_puls.remain_puls = 0;
		}
		else if (p_motor->leave_puls.remain_puls > 2000) // 加快尾部收敛
		{
			p_motor->leave_puls.remain_puls = 2000;
		}
		p_motor->leave_puls.dir = dir;
		p_motor->temp_dir = dir;
		p_motor->last_puls_number = (i + 1);
		return TRUE;
	}
	return FALSE;
}

/***************************************************************
 * Name:   uint8_t axies_z_handle(int16_t sample, motor_xyz_t *p_motor)
 * Input : 本次采样的数据, 电机对象
 * Output: void
 * Return: 是否准备执行移动 TRUE = 进行移动   FALSE = 不移动
 * Author: mw
 * Revise: V1.0
 * Description: 独立针对Z轴运动进行的算法处理
 ***************************************************************/
/***************************************************************
 * Name:   uint8_t axies_z_handle(int16_t sample, motor_xyz_t *p_motor)
 * Input : 本次采样的数据, 电机对象
 * Output: void
 * Return: 是否准备执行移动 TRUE = 进行移动   FALSE = 不移动
 * Author: mw
 * Revise: V1.0
 * Description: 独立针对Z轴运动进行的算法处理
 ***************************************************************/
uint8_t axies_z_handle(int16_t sample, motor_xyz_t *p_motor)
{
	uint16_t puls_number = 0, sample_puls_number = 0, temp_count;
	uint16_t i, pos, dir;
	float inter_vert = 0, fpos = 0, temp_puls = 0;

	// Z轴限位检查：只在超过限制且继续上升时阻止
	if (g_motor.z_limit != 0 && (g_motor_z.pos / MOTOR_STEP) > (g_motor.z_limit))
	{
		// 检查是否往上升（朝着超限的方向）
		if (abs(sample - p_motor->last_ad_pos) > 0 && p_motor->last_ad_pos > sample) // 摇杆往上推，Z轴还在继续上升
		{
			p_motor->last_ad_pos = sample;
			return 0; // 阻止继续上升
		}
		// 如果往下拉（sample < last_ad_pos），允许返回，继续处理
	}

	sample_puls_number = abs(sample - p_motor->last_ad_pos);
	if (g_motor.gear_status == COARSE)
	{
		p_motor->puls_rate = (float)(g_motor.coarse_z * MOTOR_STEP) / MOTOR_SPRING_Z_RATIO;
	}
	else if (g_motor.gear_status == FINE)
	{
		p_motor->puls_rate = (float)(g_motor.fine_z * MOTOR_STEP) / MOTOR_SPRING_Z_RATIO;
	}
	else if (g_motor.gear_status == X_FINE)
	{
		p_motor->puls_rate = (float)(g_motor.xfine_z * MOTOR_STEP) / MOTOR_SPRING_Z_RATIO;
	}
	if (sample_puls_number < 1)
	{
		p_motor->move_puls = 0;
		// 数据没有变化
		if (p_motor->leave_puls.remain_puls > 0) // 目前有大量剩余脉冲
		{
			puls_number = p_motor->leave_puls.remain_puls;
			dir = p_motor->leave_puls.dir;
		}
		else if (p_motor->sample_backbuf.puls > 0)
		{
			temp_puls = p_motor->sample_backbuf.puls / 2;
			temp_count = ceil(temp_puls);                  // 取上整
			puls_number = temp_count * p_motor->puls_rate; // 换算成正式要移动的脉冲
			dir = p_motor->temp_dir;                       // 保持原来的方向不变
			p_motor->sample_backbuf.puls = 0;
		}
		else
		{
			p_motor->last_puls_number = 0;
			return FALSE;
		}
	}
	else if (sample_puls_number >= 1) // 本次采样结果大于2
	{

		g_motor.ui_wake_up = true;
		dir = get_direction(sample, p_motor->last_ad_pos, p_motor);
		p_motor->move_puls = sample_puls_number;
		if (p_motor->leave_puls.remain_puls > 0) // 还有剩余脉冲
		{
			if (dir == p_motor->leave_puls.dir) // 同方向
			{
				puls_number = sample_puls_number * p_motor->puls_rate + p_motor->leave_puls.remain_puls; // 换算成正式要移动的脉冲
				p_motor->leave_puls.remain_puls = 0;                                                     // 重新计数
				p_motor->last_ad_pos = sample;
			}
			else // 反方向,而且剩余脉冲还不少,那么不更新坐标，继续当前脉冲和方向
			{
				puls_number = p_motor->leave_puls.remain_puls;
				dir = p_motor->leave_puls.dir; // 这个时候，我不更新历史坐标了
			}
		}
		else // 有剩余脉冲但是很少
		{
			if (dir == p_motor->leave_puls.dir) // 同方向,那么合并脉冲
			{
				temp_puls = (sample_puls_number + p_motor->sample_backbuf.puls) / 2;
				temp_count = ceil(temp_puls);                  // 取上整
				puls_number = temp_count * p_motor->puls_rate; // 换算成正式要移动的脉冲
																											 // 更新本次的取数据结果
				p_motor->sample_backbuf.puls = sample_puls_number;
				if (puls_number > 0)
				{
					p_motor->leave_puls.remain_puls = 0; // 重新计数
					p_motor->last_ad_pos = sample;
				}
			}
			else // 反方向而且脉冲很少,那么丢弃这几个脉冲,同时反向了,重新计脉冲数
			{
				p_motor->sample_backbuf.puls = 0;
				puls_number = sample_puls_number * p_motor->puls_rate; // 计算获得新的脉冲个数
				if (puls_number > 0)
				{
					p_motor->last_ad_pos = sample;
					p_motor->leave_puls.remain_puls = 0; // 重新计数
				}
			}
		}
	}
	if (dir == 0) // 正向移动
	{
		if (p_motor->id == MOTOR_IDZ)
		{
			if (CCWLS_Z)
			{
				p_motor->leave_puls.remain_puls = 0;
				g_motor.z_puls_number = 0;
				p_motor->limite_status = POSLIMITE; // 正限位
				return FALSE;
			}
		}
		if (p_motor->max_pos <= p_motor->pos) // 超过界了
		{
			p_motor->leave_puls.remain_puls = 0;
			g_motor.z_puls_number = 0;
			p_motor->limite_status = POSLIMITE; // 正限位
			return FALSE;
		}
		else if (p_motor->max_pos < p_motor->pos + puls_number)
		{
			puls_number = p_motor->max_pos - p_motor->pos; // 设置边界
		}
	}
	else
	{
		if (p_motor->id == MOTOR_IDZ)
		{
			if (CWLS_Z)
			{
				p_motor->leave_puls.remain_puls = 0;
				g_motor.z_puls_number = 0;
				p_motor->limite_status = NEGLIMITE; // 负限位
				return FALSE;
			}
		}
		if (p_motor->pos <= 0)
		{
			p_motor->leave_puls.remain_puls = 0;
			g_motor.z_puls_number = 0;
			p_motor->limite_status = NEGLIMITE; // 负限位
			return FALSE;
		}
		else if (p_motor->pos - puls_number < 0) // 正向移动范围内
		{
			puls_number = p_motor->pos; // 设置边界
		}
	}
	p_motor->limite_status = 0;
	// 这次本次脉冲最新采样的结果
	if (puls_number > 0)
	{
		g_motor.z_puls_number = 0;
		p_motor->back_count = 0; // 防止回滚计数,应对buffer缓冲区满的情况
		memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
		inter_vert = (float)(MOTOR_SEND_NUM) / (float)(puls_number);
		if (inter_vert < MININTERVER)
		{
			inter_vert = MININTERVER;
		}
		pos = fpos = 0; // 设置起始位置
		for (i = 0; i < puls_number; i++)
		{
			p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
			fpos += inter_vert;
			pos = fpos;
			if (dir == 1)
			{
				p_motor->pos--;
			}
			else
			{
				p_motor->pos++;
			}
			p_motor->back_count++;
			if (pos > MOTOR_SEND_NUM - 1)
				break;
		}
		p_motor->leave_puls.remain_puls = puls_number - (i + 1); // 看还有多少个因为速度平滑没有处理完的脉冲
		if (p_motor->leave_puls.remain_puls < 0)
		{
			p_motor->leave_puls.remain_puls = 0;
		}
		else if (p_motor->leave_puls.remain_puls > 3000)
		{
			p_motor->leave_puls.remain_puls = 3000;
		}
		p_motor->leave_puls.dir = dir;
		p_motor->last_puls_number = (i + 1);
		p_motor->temp_dir = dir;
		return TRUE;
	}
	return FALSE;
}

/***************************************************************
 * Name:   uint8_t get_timer7_start_up_flag(void)
 * Input : void
 * Output: void
 * Return: tim7标志
 * Author: mw
 * Revise: V1.0
 * Description: 获取Tim7是否启动对应的设置标签
 ***************************************************************/
uint8_t get_timer7_start_up_flag(void)
{
	return g_motor.if_tim7_start_up;
}

/***************************************************************
 * Name:   uint8_t get_timer7_start_up_flag(void)
 * Input : flag ；标志位
 * Output: void
 * Return: tim7标志
 * Author: mw
 * Revise: V1.0
 * Description: 当时钟7开始启动以后,设置一个标志位
 ***************************************************************/
void set_timer7_start_up_flag(uint8_t flag)
{
	g_motor.if_tim7_start_up = flag;
}

/***************************************************************
 * Name:   void set_motor_accel(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: tim7标志
 * Author: mw
 * Revise: V1.0
 * Description: 设置马达的减速
 ***************************************************************/
void set_motor_accel(motor_xyz_t *p_motor)
{
	p_motor->run_state = RUN_ACCEL;
}

/***************************************************************
 * Name:   void set_motor_org_accel(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 设置回原点操作的初始值
 ***************************************************************/
void set_motor_org_accel(motor_xyz_t *p_motor)
{
	p_motor->temp_dir = 1;
	p_motor->org_state = ORG_ACCEL;
	p_motor->last_intervert = 120; // 表示开始启动
	p_motor->buf_pos_ext = 0;
	p_motor->limite_status = 1;
	set_motor_accel(p_motor); // 启动加速
}
/***************************************************************
 * Name:   void switch_go_home(void)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 进行位置回0的处理函数
 ***************************************************************/
void switch_go_home(void)
{
	HAL_TIM_Base_Stop_IT(&htim6);		 // 停止重新启动AD采样时钟
	set_motor_org_accel(&g_motor_x); // 设置启动
	set_motor_org_accel(&g_motor_y); // 设置启动
	set_motor_org_accel(&g_motor_z); // 设置启动
	if (!get_timer7_start_up_flag())
	{
		HAL_TIM_Base_Start_IT(&htim7); // 启动自动运行时钟
		set_timer7_start_up_flag(TRUE);
	}
}

/***************************************************************
 * Name:   void switch_goto_position(motor_xyz_t *p_motor, uint32_t target_position)
 * Input : 消息对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 进行pos位置移动的处理函数
 ***************************************************************/
void switch_goto_position(motor_xyz_t *p_motor, uint32_t target_position)
{
	if (p_motor != NULL)
	{
		if (p_motor->pos == target_position)
		{
			return;
		}
		if (p_motor->pos < target_position)
		{
			p_motor->temp_dir = 0;
			p_motor->dist = target_position - p_motor->pos;
		}
		else
		{
			p_motor->temp_dir = 1;													// 确定移动方向
			p_motor->dist = p_motor->pos - target_position; // 确定移动距离
		}
		p_motor->run_state = RUN_ACCEL; // 开始启动
		p_motor->limite_status = 1;
		p_motor->last_intervert = p_motor->start_and_stop_intervert; // 设置启动速度
																																 // printf("pos: %d, dist: %d, position: %d\r\n", p_motor->pos, p_motor->dist, target_position);
	}
	if (!get_timer7_start_up_flag()) // 启动移动之中开始移动
	{
		HAL_TIM_Base_Stop_IT(&htim6); // 停止重新启动AD采样时钟
		HAL_TIM_Base_Start_IT(&htim7);
		set_timer7_start_up_flag(TRUE);
	}
}

/***************************************************************
 * Name:   void set_motor_decel(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 设置马达的减速状态
 ***************************************************************/
void set_motor_decel(motor_xyz_t *p_motor)
{
	p_motor->run_state = RUN_DECEL;
}

/***************************************************************
 * Name:   void set_motor_org_in_decel(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 设置电机回0国车过中,进行减速处理的状态
 ***************************************************************/
void set_motor_org_in_decel(motor_xyz_t *p_motor)
{
	p_motor->org_state = ORG_IN;
	set_motor_decel(p_motor);
}

/***************************************************************
 * Name:   void org_accel_and_run(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 执行弹性区连续运动的中控函数,根据X,Y的输入值，判定具体执行哪一种平移操作
 ***************************************************************/
void org_accel_and_run(motor_xyz_t *p_motor)
{
	uint16_t pos = 0;
	switch (p_motor->id)
	{
	case MOTOR_IDX:
	{
		if (CWLS_X) // 状态变更,检测到边界
		{
			set_motor_org_in_decel(p_motor);
		}
		break;
	}
	case MOTOR_IDY:
	{
		if (CWLS_Y) // 状态变更,检测到边界
		{
			set_motor_org_in_decel(p_motor);
		}
		break;
	}
	case MOTOR_IDZ:
	{
		if (CWLS_Z) // 状态变更,检测到边界
		{
			set_motor_org_in_decel(p_motor);
		}
		break;
	}
	}
	memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
	pos = p_motor->buf_pos_ext;
	for (uint16_t i = 0; i < MOTOR_SEND_NUM; i++) // 每次不超过100脉冲
	{
		p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
		p_motor->pos--;
		pos += p_motor->last_intervert;
		if (pos > MOTOR_SEND_NUM - 1)
			break;
	}
	if (p_motor->pos <= 0)
	{
		p_motor->pos = 0;
	}
	p_motor->buf_pos_ext = pos % MOTOR_SEND_NUM;
	// if(p_motor->id == MOTOR_IDX)
	// {
	// 	printf("%d %d %d\r\n", p_motor->buf_pos_ext, (uint16_t)p_motor->last_intervert, p_motor->target_intervert);
	// }
	if (p_motor->last_intervert > p_motor->target_intervert)
	{
		p_motor->last_intervert -= 2;
	}
	else
	{
		p_motor->last_intervert = p_motor->target_intervert; // 达到目标速度了
	}
}

/***************************************************************
 * Name:   void set_motor_run(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description: 设置马达的运行状态
 ***************************************************************/
void set_motor_run(motor_xyz_t *p_motor)
{
	p_motor->run_state = RUN_RUN;
}

/***************************************************************
 * Name:   void set_motor_org_in_reverse(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:设置电机回0国车过中,进行反向处理的状态
 ***************************************************************/
void set_motor_org_in_reverse(motor_xyz_t *p_motor)
{
	p_motor->org_state = ORG_INREV;
	set_motor_run(p_motor);
}

/***************************************************************
 * Name:   void motor_org_in_decel(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机回0的减速操作
 ***************************************************************/
void motor_org_in_decel(motor_xyz_t *p_motor)
{
	uint16_t pos = 0;
	memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
	pos = p_motor->buf_pos_ext;
	for (uint16_t i = 0; i < MOTOR_SEND_NUM; i++) // 每次不超过100脉冲
	{
		p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
		pos += p_motor->last_intervert;
		if (pos > MOTOR_SEND_NUM)
			break;
	}
	p_motor->buf_pos_ext = pos % MOTOR_SEND_NUM;
	if (p_motor->last_intervert < p_motor->start_and_stop_intervert)
	{
		p_motor->last_intervert += 2;
	}
	else // 已经到达了减速停止的速度了
	{
		set_motor_org_in_reverse(p_motor);
	}
}

/***************************************************************
 * Name:   void reset_motor_start_speed(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:复位电机初始化速度
 ***************************************************************/
void reset_motor_start_speed(void)
{
	g_motor_x.last_intervert = g_motor_x.start_and_stop_intervert;
	g_motor_y.last_intervert = g_motor_y.start_and_stop_intervert;
	g_motor_z.last_intervert = g_motor_z.start_and_stop_intervert;

	// printf("g_motor_x.last_intervert %f  %f %f \r\n",g_motor_x.last_intervert, g_motor_y.last_intervert, g_motor_z.last_intervert);
}

/***************************************************************
 * Name:   void reinit_motor(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:复位电机初始化值
 ***************************************************************/
void reinit_motor(void)
{
	g_motor_x.send_state = SEND_IDLE;
	g_motor_x.leave_puls.remain_puls = 0;
	g_motor_x.leave_puls.dir = 0; // 初始化方向，防止使用未定义值
	g_motor_x.sample_backbuf.puls = 0;
	g_motor_x.org_state = ORG_NULL;
	init_deque(g_motor_x.p_deque);

	g_motor_y.send_state = SEND_IDLE;
	g_motor_y.leave_puls.remain_puls = 0;
	g_motor_y.leave_puls.dir = 0; // 初始化方向，防止使用未定义值
	g_motor_y.sample_backbuf.puls = 0;
	g_motor_y.org_state = ORG_NULL;
	init_deque(g_motor_y.p_deque);

	g_motor_z.send_state = SEND_IDLE;
	g_motor_z.leave_puls.remain_puls = 0;
	g_motor_z.leave_puls.dir = 0; // 初始化方向，防止使用未定义值
	g_motor_z.sample_backbuf.puls = 0;
	g_motor_z.org_state = ORG_NULL;
	init_deque(g_motor_z.p_deque);
}

/***************************************************************
 * Name:   void set_motor_stop(motor_xyz_t *p_motor)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:设置电机停止
 ***************************************************************/
void set_motor_stop(motor_xyz_t *p_motor)
{
	p_motor->run_state = RUN_NULL;
	p_motor->limite_status = 0; // 停止运动

	if (g_motor_x.run_state == RUN_NULL && g_motor_y.run_state == RUN_NULL && g_motor_z.run_state == RUN_NULL)
	{
		HAL_TIM_Base_Stop_IT(&htim7); // 停止自动运行时钟
		set_timer7_start_up_flag(FALSE);
		// 准备做一个坐标同步,模拟一次按键释放,然后启动AD
		g_motor.joy_key_press = TRUE; // 模拟释放摇杆按键
		// Clean Z轴积累的脉冲
		g_motor.z_puls_number = 0; // 清理Z脉冲的个数
		reset_motor_start_speed();
		// delay_ms(100);
		reinit_motor();
		HAL_TIM_Base_Start_IT(&htim6); // 重新启动AD采样时钟
	}
}

/***************************************************************
 * Name:   void set_motor_org_stop(motor_xyz_t *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:设置电机回0国车过中,停止的状态
 ***************************************************************/
void set_motor_org_stop(motor_xyz_t *p_motor)
{
	p_motor->org_state = ORG_NULL;
	p_motor->pos = 0; // 获得基准0位
	set_motor_stop(p_motor);
}

/***************************************************************
 * Name:   void motor_org_in_rev(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机回0的反转动作处理
 ***************************************************************/
void motor_org_in_rev(motor_xyz_t *p_motor)
{
	uint16_t pos = 0;

	switch (p_motor->id)
	{
	case MOTOR_IDX:
	{
		if (!CWLS_X) // 反向运动时,检测限位开关释放(离开限位开关边缘)
		{
			memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
			set_motor_org_stop(p_motor);
			return;
		}
		break;
	}

	case MOTOR_IDY:
	{
		if (!CWLS_Y) // 反向运动时,检测限位开关释放(离开限位开关边缘)
		{
			memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
			set_motor_org_stop(p_motor);
			return;
		}
		break;
	}
	case MOTOR_IDZ:
	{
		if (!CWLS_Z) // 反向运动时,检测限位开关释放(离开限位开关边缘)
		{
			memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
			set_motor_org_stop(p_motor);
			return;
		}
		break;
	}
	}
	memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
	p_motor->temp_dir = 0; // 反向运动
	p_motor->last_intervert = 16;
	pos = p_motor->buf_pos_ext;
	for (uint16_t i = 0; i < MOTOR_SEND_NUM; i++) // 每次不超过100脉冲
	{
		p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
		pos += p_motor->last_intervert;					// 这个值其实是固定的值了
		if (pos > MOTOR_SEND_NUM)
			break;
	}
	p_motor->buf_pos_ext = pos % MOTOR_SEND_NUM;
}

/***************************************************************
 * Name:   uint8_t run_accel(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机pos位置连续运动的加速阶段的处理
 ***************************************************************/
uint8_t run_accel(motor_xyz_t *p_motor)
{
	uint16_t i, ucpos;
	switch (p_motor->id)
	{
	case MOTOR_IDX:
	{
		if (CCWLS_X && p_motor->temp_dir == 0) // 状态变更,检测到正边界
		{
			p_motor->run_state = RUN_DECEL; // 减速停止
		}
		break;
	}
	case MOTOR_IDY:
	{
		if (CCWLS_Y && p_motor->temp_dir == 0) // 状态变更,检测到正边界
		{
			p_motor->run_state = RUN_DECEL; // 减速停止
		}
		break;
	}
	case MOTOR_IDZ:
	{
		if (CCWLS_Z && p_motor->temp_dir == 0) // 状态变更,检测正到边界
		{
			p_motor->run_state = RUN_DECEL; // 减速停止
		}
		break;
	}
	}
	memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
	ucpos = p_motor->buf_pos_ext;
	p_motor->back_count = 0;
	// printf("p_motor->last_intervert = %d %d %f %d %d\r\n", p_motor->run_state, ucpos, p_motor->last_intervert, p_motor->target_intervert, p_motor->dist);
	// if(p_motor->id == MOTOR_IDX)
	// {
	// 	printf("%.1f %.1f\r\n", p_motor->last_intervert, p_motor->target_intervert);
	// }
	for (i = 0; i < MOTOR_SEND_NUM; i++) // 每次不超过100脉冲
	{
		p_motor->gen_data_buf[ucpos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
		p_motor->dist--;
		if (p_motor->temp_dir == 0)
		{
			p_motor->pos++;
		}
		else
		{
			p_motor->pos--;
		}
		p_motor->back_count++;
		ucpos += p_motor->last_intervert; // 距离目标25puls减速
		if (ucpos > MOTOR_SEND_NUM - 1 || p_motor->dist <= 10 * MOTOR_SEND_NUM)
			break;
	}
	// if(p_motor->id == MOTOR_IDX)
	// {
	// 	printf("%d %d\r\n", p_motor->dist, p_motor->pos);
	// }
	p_motor->buf_pos_ext = ucpos % MOTOR_SEND_NUM;
	if (p_motor->last_intervert > p_motor->target_intervert)
	{
		p_motor->last_intervert -= 2;
	}
	else
	{
		p_motor->last_intervert = p_motor->target_intervert; // 达到目标速度了
	}
	if (p_motor->dist <= 10 * MOTOR_SEND_NUM) // 距离目标250脉冲,开始减速
	{
		p_motor->run_state = RUN_DECEL; // 进入减速区间
	}

	if (p_motor->back_count > 0)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/***************************************************************
 * Name:   uint8_t run_decel(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机pos位置连续运动的减速运动的处理
 ***************************************************************/
uint8_t run_decel(motor_xyz_t *p_motor)
{
	// 判定本电机到达目标
	uint16_t i, pos;
	uint32_t motor_x_sample = 0, motor_y_sample = 0;
	memset(p_motor->gen_data_buf, 0, sizeof(p_motor->gen_data_buf));
	pos = p_motor->buf_pos_ext;
	p_motor->back_count = 0;
	if (p_motor->dist > 0)
	{
		if (p_motor->last_intervert < p_motor->start_and_stop_intervert)
		{
			p_motor->last_intervert++;
		}

		for (i = 0; i < MOTOR_SEND_NUM; i++) // 每次不超过100脉冲
		{
			p_motor->gen_data_buf[pos] = PULSWIDTH; // 占据慢一个16us的脉冲格子
			p_motor->dist--;
			(p_motor->temp_dir == 0) ? p_motor->pos++ : p_motor->pos--;
			p_motor->back_count++;
			pos += p_motor->last_intervert;
			if (pos > MOTOR_SEND_NUM - 1 || p_motor->dist == 0)
				break;
		}
		p_motor->buf_pos_ext = pos % MOTOR_SEND_NUM;
	}

	if (p_motor->dist == 0)
	{
		set_motor_stop(p_motor);
		return FALSE;
	}
	if (p_motor->back_count > 0)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

/***************************************************************
 * Name:   uint8_t run_status_machine(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机加减速运行
 ***************************************************************/
uint8_t run_status_machine(motor_xyz_t *p_motor)
{
	uint8_t ret_value = FALSE;
	switch (p_motor->run_state)
	{
	case RUN_ACCEL:
		ret_value = run_accel(p_motor);
		break;
	case RUN_DECEL:
		ret_value = run_decel(p_motor);
		break;
	default:
		break;
	}
	return ret_value;
}

/***************************************************************
 * Name:   void org_status_machine(motor_xyz_t  *p_motor)
 * Input : 电机对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机匀速加减速运行
 ***************************************************************/
void org_status_machine(motor_xyz_t *p_motor)
{
	switch (p_motor->org_state)
	{
	case ORG_ACCEL: // 加速
	{
		org_accel_and_run(p_motor);
		break;
	}
	case ORG_IN: // 进入边界
	{
		motor_org_in_decel(p_motor);
		break;
	}
	case ORG_INREV: // 准备反向
	{
		motor_org_in_rev(p_motor);
		break;
	}
	default:
		break;
	}
}

/***************************************************************
 * Name:   void init_spi_driver(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:设置驱动器的基本参数
 ***************************************************************/
void init_spi_driver(void)
{
	motor_spi_init(MOTOR_IDX - 1);
	motor_spi_init(MOTOR_IDY - 1);
	motor_spi_init(MOTOR_IDZ - 1);
}

/***************************************************************
 * Name:   void set_motor_base_info(motor_xyz_t *p_motor,uint8_t id, uint32_t channel, deque_t *p_queue)
 * Input : 电机对象, 设备id, 对应的PWM通道, 电机对象的数据存储队列。
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:设置电机对象的基本信息, 其实就是关联参数给电机对象, 电机对象的对象ID，通道号，还有存储队列是预先设定的
 ***************************************************************/
void set_motor_base_info(motor_xyz_t *p_motor, uint8_t id, uint32_t channel, deque_t *p_queue)
{
	p_motor->channel = channel;
	p_motor->id = id;
	if (p_motor->id == MOTOR_IDZ)
	{
		p_motor->max_pos = MAX_DEFAULT_Z_POS;
	}
	else
	{
		p_motor->max_pos = MAX_DEFAULT_X_POS;
	}
	p_motor->pos = 50;					// 初始化给一个值
	p_motor->limite_status = 0; // 初始化限制状态 0 = 停止  1 = 运行  2=负限位  3 = 正限位
	p_motor->puls_rate = 1.0f;	// 初始化,设置成1000um工作区
	p_motor->p_deque = p_queue;
	p_motor->target_intervert = 2;					 // 目标移动速度,可以配置
	p_motor->start_and_stop_intervert = 150; // 这个启停的一个基础速度,可以固定下来
	p_motor->last_intervert = p_motor->start_and_stop_intervert;
	p_motor->send_state = SEND_IDLE;
	init_deque(p_motor->p_deque); // 初始化每一个队列
}

/***************************************************************
 * Name:   void motor_init(void)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:电机初始化
 ***************************************************************/
void motor_init(void)
{
	init_spi_driver();						 // 电机初始化
	HAL_TIM_Base_Start_IT(&htim7); // 启动定时器并开启中断
	set_motor_base_info(&g_motor_x, MOTOR_IDX, TIM_CHANNEL_1, &g_deque_for_motor_x);
	set_motor_base_info(&g_motor_y, MOTOR_IDY, TIM_CHANNEL_2, &g_deque_for_motor_y);
	set_motor_base_info(&g_motor_z, MOTOR_IDZ, TIM_CHANNEL_3, &g_deque_for_motor_z);
	HAL_TIM_Base_Stop_IT(&htim7);
}

/***************************************************************
 * Name:   void tim7_upreset_callback(TIM_HandleTypeDef *p_htim)
 * Input : 时钟对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:回0和Pos移动这种连续匀速运动,采用了TIM7时钟进行连续控制
 ***************************************************************/
void tim7_upreset_callback(TIM_HandleTypeDef *p_htim) // 每2.58ms产生一次中断
{
	if (g_motor_x.org_state != ORG_NULL) // 回原点操作
	{
		org_status_machine(&g_motor_x);
		send_out_puls(&g_motor_x);
	}
	else if (g_motor_x.run_state != RUN_NULL) // 位移操作
	{
		if (run_status_machine(&g_motor_x))
		{
			send_out_puls(&g_motor_x);
		}
	}

	if (g_motor_y.org_state != ORG_NULL)
	{
		org_status_machine(&g_motor_y);
		send_out_puls(&g_motor_y);
	}
	else if (g_motor_y.run_state != RUN_NULL)
	{
		if (run_status_machine(&g_motor_y))
		{
			send_out_puls(&g_motor_y);
		}
	}

	if (g_motor_z.org_state != ORG_NULL)
	{
		org_status_machine(&g_motor_z);
		send_out_puls(&g_motor_z);
	}
	else if (g_motor_z.run_state != RUN_NULL)
	{
		if (run_status_machine(&g_motor_z))
		{
			send_out_puls(&g_motor_z);
		}
	}
}

/***************************************************************
 * Name:   void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
 * Input : 时钟对象
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.0
 * Description:回调判断一轮数据发送完成
 ***************************************************************/
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *p_htim)
{
	if (p_htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	{
		send_out_data(&g_motor_x, p_htim, TIM_CHANNEL_1);
		return;
	}
	else if (p_htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
	{
		send_out_data(&g_motor_y, p_htim, TIM_CHANNEL_2);
		return;
	}
	else if (p_htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
	{
		send_out_data(&g_motor_z, p_htim, TIM_CHANNEL_3);
		return;
	}
}

/***************************************************************
 * Name:   void tim6_upreset_callback(TIM_HandleTypeDef *p_htim)
 * Input : void
 * Output: void
 * Return: void
 * Author: mw
 * Revise: V1.1
 * Description: tim6 adc dma 采集摇杆数据
 ***************************************************************/
void tim6_upreset_callback(TIM_HandleTypeDef *p_htim)
{
	uint8_t dir;
	joy_process();			// 获取摇杆xy数据并进行滤波处理
	encoder_process();	// 编码器的旋转步数和方向，并更新编码器的差值
	key_press_handle(); // 摇杆释放后需要kalman滤波稳定处理,防止抖动
	if (g_motor.joy_key_press)
	{
		return;
	}
	g_motor.work_range = movement_range();

	if (g_motor.control_release_flag) // 按键释放后,摇杆控制
	{
		if (check_area(g_joy.x, g_joy.y)) // 检测比例区间
		{
			if (axies_handle_in_fine(g_joy.x, &g_motor_x))
			{
				send_out_puls(&g_motor_x);
			}
			if (!g_motor.y_off)
			{
				if (axies_handle_in_fine(g_joy.y, &g_motor_y))
				{
					send_out_puls(&g_motor_y);
				}
			}
			if (axies_z_handle(g_joy.z, &g_motor_z))
			{
				send_out_puls(&g_motor_z);
			}
		}
		else // 弹性区间
		{
			if (g_joy.x <= g_motor.x_left) // 右弹性区间 小于左弹性区间向左运动
			{
				dir = 1;
				if (do_continue_move(dir, &g_motor_x))
				{
					send_out_puls(&g_motor_x);
				}
			}
			else if (g_joy.x >= g_motor.x_right) // 左弹性区间 小于左弹性区间向左运动
			{
				dir = 0;
				if (do_continue_move(dir, &g_motor_x))
				{
					send_out_puls(&g_motor_x);
				}
			}
			else
			{
				if (axies_handle_in_fine(g_joy.x, &g_motor_x)) // 正常区域
				{
					send_out_puls(&g_motor_x);
				}
			}
			if (!g_motor.y_off)
			{
				if (g_joy.y <= g_motor.y_low)
				{
					dir = 1;
					if (do_continue_move(dir, &g_motor_y))
					{
						send_out_puls(&g_motor_y);
					}
				}
				else if (g_joy.y >= g_motor.y_upper)
				{
					dir = 0;
					if (do_continue_move(dir, &g_motor_y))
					{
						send_out_puls(&g_motor_y);
					}
				}
				else
				{
					if (axies_handle_in_fine(g_joy.y, &g_motor_y)) // 正常区域
					{
						send_out_puls(&g_motor_y);
					}
				}
			}
		}
	}
}

/*****************************************************************************
**                            End of File
******************************************************************************/

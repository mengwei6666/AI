/***************************************************************
* FileName    : joystick.c
* Description : 控制摇杆处理
* Version     : V1.0
* Author      : mw
* Date        : 20251119
* History     :
**************************************************************/
#include "includes.h"
joy_t g_joy;



/***************************************************************
* Name:   uint16_t kalmanfilter_dealdata(uint8_t ucCh,uint16_t wData)
* Input : ucCh=通道号    WData = 本次输入的数据
* Output: 卡尔曼滤波后的返回结果
* Return: void
* Author: mw
* Revise: V1.1
* Description: 卡尔曼滤波函数,对输入的数据进行卡尔曼滤波 	迭代法进行数据滤波
***************************************************************/
uint16_t kalmanfilter_dealdata(uint8_t ch,uint16_t data)
{
	static float g_p[2]={10.0f,10.0f};					//估计误差协方差 表示当前估计值的不确定度
	static float g_q[2]={0.0001f,0.0001f};			//过程噪声协方差 系统本身的噪声（越小=系统越稳定）
	static float g_r[2]={0.005f,0.005f};				//测量噪声协方差 表示测量值的不确定度（越小=测量值越准确）
	static float g_kgain[2]={0.0f,0.0f};				//卡尔曼增益 决定新测量值的权重
	static uint16_t g_olddata[2] = {0}; 				//上次滤波结果 状态估计值
	/*第1步：计算卡尔曼增益 K = P/(P+R)
		K 范围 [0,1]
		K≈1 时：P>>R，估计误差大，更相信测量值
		K≈0 时：P<<R，测量噪声大，更相信预测值*/
	g_kgain[ch] = g_p[ch]/(g_p[ch]+g_r[ch]);	

	/*第2步：状态更新 x̂ = x̂⁻ + K*(z - x̂⁻)
		加权平均：新估计 = 旧估计 + K * (测量值 - 旧估计)
		即：新估计 = (1-K)*旧估计 + K*测量值*/
	data = g_olddata[ch]+(g_kgain[ch]*(float)(data-g_olddata[ch]));//进行滤波计算
	
	/*第3步：更新误差协方差 P = (1-K)*P + Q 更新后的不确定度，加上过程噪声Q*/
	g_p[ch] = (1-g_kgain[ch])*g_p[ch] + g_q[ch];											           //计算下一次的误差协方差
	
	/*第4步：保存当前估计值供下次使用*/
	g_olddata[ch] = data;									   //更新滤波后的值，下次滤波权限
	return data;
}

/***************************************************************
* Name:   void xy_avg(uint32_t *motor_x_sample,uint32_t *motor_y_sample)
* Input : 采样的X值和采样的Y值的地址
* Output: 采样的X值和采样的Y值的平均结果,通过地址返回
* Return: void
* Author: mw
* Revise: V1.1
* Description: 分别对X和Y摇杆的每一轮历史的50个数据进行平均
***************************************************************/
void xy_avg(uint16_t *p_x,uint16_t *p_y)
{
	uint32_t sum_x = 0;
	uint32_t sum_y = 0;
	for(uint8_t i = 0; i < ADC_SAMPLE_NUM; i++)
	{
		sum_y += g_joy.buf[i * 2];
		sum_x += g_joy.buf[i * 2 + 1];
		// printf("%d %d %d %d %d\r\n", i, sum_x ,sum_y, g_joy.buf[i * 2], g_joy.buf[i * 2 + 1]);
	}
	*p_x = sum_x / ADC_SAMPLE_NUM;
	*p_y = sum_y / ADC_SAMPLE_NUM;
}


/***************************************************************
* Name:   void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 回调判断一轮采集完成
***************************************************************/
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *p_hadc)
{
	HAL_ADC_Stop_DMA(&hadc3);
}

/***************************************************************
* Name:   void joystick_init(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 摇杆初始化
***************************************************************/
void joystick_init(void)
{
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);	// 启动编码器接口
	HAL_TIM_Base_Start_IT(&htim3);	//启动定时器并开启中断
	HAL_TIM_Base_Start_IT(&htim6);	//启动定时器并开启中断
	memset(&g_joy, 0, sizeof(g_joy));
}

/***************************************************************
* Name:   void joy_process(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 获取摇杆xy数据并进行滤波处理
***************************************************************/
void joy_process(void)
{
	HAL_ADC_Start_DMA(&hadc3, (uint32_t *)g_joy.buf, ADC_DMA_SAMPLE_NUM); //启动ADC DMA采集 一共采集100个数据 x 50个 y 50个
	xy_avg(&g_joy.x,&g_joy.y); 
	g_joy.x = kalmanfilter_dealdata(0,g_joy.x);
	g_joy.y = kalmanfilter_dealdata(1,g_joy.y);
	// printf("joy x=%d y=%d\r\n",g_joy.x,g_joy.y);
}


/***************************************************************
* Name:   void key_press_handle(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 摇杆释放后需要kalman滤波稳定处理
***************************************************************/
void key_press_handle(void)
{
	if(g_motor.joy_key_press) 
	{
		if(g_motor.kalman_count++ > 100)
		{
			g_motor.kalman_count = 0;
			g_motor.joy_key_press = FALSE;
			g_motor_x.last_ad_pos = g_joy.x;
			g_motor_y.last_ad_pos = g_joy.y;
			// printf("+++++++ %d %d %d %d\r\n", g_joy.x, g_motor_x.last_ad_pos, g_joy.y, g_motor_y.last_ad_pos);
		}
		return;
	}
}



/***************************************************************
* Name:   void encoder_process(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.0
* Description:编码器的旋转步数和方向，并更新编码器的差值
***************************************************************/
void encoder_process(void)  
{
	static uint16_t s_last_cnt = 0;
	/* 原子读取计数器（16 位）并计算差值（考虑回绕） */
	uint16_t current_cnt = (uint16_t)TIM3->CNT;
	int16_t delta = (int16_t)(s_last_cnt - current_cnt); /* 以 int16 解释差值以处理回绕 */

	/* 如果没有变化，直接返回，减少后续计算 */
	if (delta == 0)
	{
		s_last_cnt = current_cnt;
		return;
	}

	/* 限制单次突变（例如通讯/噪声导致的跳变） */
	if (delta > ENCODER_MAX_DELTA) 
	{
		delta = ENCODER_MAX_DELTA;
	}
	else if (delta < -ENCODER_MAX_DELTA) 
	{
		delta = -ENCODER_MAX_DELTA;
	}

	g_joy.z += delta; //更新全局状态
	if (g_joy.z > INT16_MAX) 
	{
		g_joy.z = INT16_MAX;
	} 
	else if (g_joy.z < INT16_MIN) 
	{
		g_joy.z= INT16_MIN;
	}
	s_last_cnt = current_cnt;
}



/*****************************************************************************
**                            End of File
******************************************************************************/


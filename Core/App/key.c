/***************************************************************
* FileName    : key.h
* Description : 按键功能处理
* Version     : V1.0
* Author      : mw
* Date        : 20251201
* History     :
**************************************************************/
#include "includes.h"
/***************************************************************
* Name:   void key_null(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键空处理函数* 空处理函数（用于未定义的事件）
***************************************************************/
void key_null(void)
{
}

/***************************************************************
* Name:   void clean_mpz100(uint8_t set)
* Input : uint8_t set
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 洗针控制函数
***************************************************************/
void clean_mpz100(uint8_t set)
{
  HAL_GPIO_WritePin(CLEAN_TO_MPZ100_GPIO_Port,CLEAN_TO_MPZ100_Pin,set); 
}

/***************************************************************
* Name:   void POS1_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: POS1单击处理
***************************************************************/
void pos1_single(void)
{
	printf("pos1_single\r\n");
	if(g_motor.pos_state.status == RUNNING 
		|| g_param.pos1.enable == 0 
		|| (g_motor.pos_state.flag == POS1 && g_motor.pos_state.status == ARRIVED)) //在运行或没数据或在位
	{
		return;
	}
	g_motor.pos_state.flag = POS1;
	g_motor.pos_state.status = RUNNING;
	if(g_motor.y_off)
	{
		g_motor.y_off_flag = true;
		g_motor.y_off = false;
	}
	g_motor_x.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	g_motor_y.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	g_motor_z.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	printf("motor_go_home_back: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

	if(g_motor_x.target_intervert <=	MININTERVER)
	{
		g_motor_x.target_intervert = MININTERVER;
	}
	if(g_motor_y.target_intervert <=	MININTERVER)
	{
		g_motor_y.target_intervert = MININTERVER;
	}
	if(g_motor_z.target_intervert <=	MININTERVER)	
	{
		g_motor_z.target_intervert = MININTERVER;
	}
	if(g_motor.z_limit != 0  && (g_param.pos1.z_pos > (g_motor.z_limit * MOTOR_STEP)))
	{
		switch_goto_position(&g_motor_z, g_motor.z_limit * MOTOR_STEP);
	}
	else
	{
		switch_goto_position(&g_motor_z, g_param.pos1.z_pos);
	}
	switch_goto_position(&g_motor_x, g_param.pos1.x_pos);
	switch_goto_position(&g_motor_y, g_param.pos1.y_pos);

}

/***************************************************************
* Name:   void pos2_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键2单击处理
***************************************************************/
void pos2_single(void)
{
	printf("pos2_single\r\n");
	if(g_motor.pos_state.status == RUNNING 
		|| g_param.pos2.enable == 0 
		|| (g_motor.pos_state.flag == POS2 && g_motor.pos_state.status == ARRIVED)) //在运行或没数据或在位
	{
		return;
	}
	g_motor.pos_state.flag = POS2;
	g_motor.pos_state.status = RUNNING;
	if(g_motor.y_off)
	{
		g_motor.y_off_flag = true;
		g_motor.y_off = false;
	}
		/*4 ==  1000um/s 当前 一个脉冲5us 1000个5ms*/
	g_motor_x.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed);  // 1000个  发送  g_motor.return_speed / 4
	g_motor_y.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	g_motor_z.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	printf("motor_go_home_back: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

	if(g_motor_x.target_intervert <=	MININTERVER)
	{
		g_motor_x.target_intervert = MININTERVER;
	}
	if(g_motor_y.target_intervert <=	MININTERVER)
	{
		g_motor_y.target_intervert = MININTERVER;
	}
	if(g_motor_z.target_intervert <=	MININTERVER)	
	{
		g_motor_z.target_intervert = MININTERVER;
	}
	if(g_motor.z_limit != 0  && (g_param.pos2.z_pos > (g_motor.z_limit * MOTOR_STEP)))
	{
		switch_goto_position(&g_motor_z, g_motor.z_limit * MOTOR_STEP);
	}
	else
	{
		switch_goto_position(&g_motor_z, g_param.pos2.z_pos);
	}
	switch_goto_position(&g_motor_x, g_param.pos2.x_pos);
	switch_goto_position(&g_motor_y, g_param.pos2.y_pos);

}

/***************************************************************
* Name:   void pos3_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键3单击处理
***************************************************************/
void pos3_single(void)
{
	printf("pos3_single\r\n");
	if(g_motor.pos_state.status == RUNNING 
		|| g_param.pos3.enable == 0 
		|| (g_motor.pos_state.flag == POS3 && g_motor.pos_state.status == ARRIVED)) //在运行或没数据或在位
	{
		return;
	}
	g_motor.pos_state.flag = POS3;
	g_motor.pos_state.status = RUNNING;
	if(g_motor.y_off)
	{
		g_motor.y_off_flag = true;
		g_motor.y_off = false;
	}
		/*4 ==  1000um/s 当前 一个脉冲5us 1000个5ms*/
	g_motor_x.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed);  // 1000个  发送  g_motor.return_speed / 4
	g_motor_y.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	g_motor_z.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
	printf("motor_go_home_back: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

	if(g_motor_x.target_intervert <=	MININTERVER)
	{
		g_motor_x.target_intervert = MININTERVER;
	}
	if(g_motor_y.target_intervert <=	MININTERVER)
	{
		g_motor_y.target_intervert = MININTERVER;
	}
	if(g_motor_z.target_intervert <=	MININTERVER)	
	{
		g_motor_z.target_intervert = MININTERVER;
	}
	if(g_motor.z_limit != 0  && (g_param.pos3.z_pos > (g_motor.z_limit * MOTOR_STEP)))
	{
		switch_goto_position(&g_motor_z, g_motor.z_limit * MOTOR_STEP);
	}
	else
	{
		switch_goto_position(&g_motor_z, g_param.pos3.z_pos);
	}

	switch_goto_position(&g_motor_x, g_param.pos3.x_pos);
	switch_goto_position(&g_motor_y, g_param.pos3.y_pos);

}


/***************************************************************
* Name:   void pos1_long(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键1长按处理
***************************************************************/
void pos1_long(void)
{
	if (!g_key[0].long_flag) 
	{
		printf("pos1_long\r\n");
		g_key[0].long_flag = true;  // 标记长按事件已经处理
		if(g_motor.pos_state.status == RUNNING)
		{
			return;
		}
		if(g_param.pos1.enable != 0 && g_motor.pos_state.flag == POS1 && g_motor.pos_state.status == ARRIVED) //参数不为空，当前选中且到位
		{
			g_param.pos1.enable = 0;
			g_param.pos1.x_pos = 0;
			g_param.pos1.y_pos = 0;
			g_param.pos1.z_pos = 0;
			g_motor.pos_state.flag = NONE;
			g_motor.pos_state.status = NONE_ARRIVED;
		}
		else
		{
			g_param.pos1.enable = 1;
			g_param.pos1.x_pos = g_motor_x.pos;
			g_param.pos1.y_pos = g_motor_y.pos;
			g_param.pos1.z_pos = g_motor_z.pos;
			g_motor.pos_state.flag = POS1;
			g_motor.pos_state.status = ARRIVED;
		}
		param_save(&g_param);//将校验值存入eeprom
	}
}

/***************************************************************
* Name:   void pos2_long(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键2长按处理
***************************************************************/
void pos2_long(void)
{
		// 只执行一次，如果长按事件没有处理过
	if (!g_key[1].long_flag) 
	{
		printf("pos2_long\r\n");
		g_key[1].long_flag = true;  // 标记长按事件已经处理
		if(g_motor.pos_state.status == RUNNING)
		{
			return;
		}
		if(g_param.pos2.enable != 0 && g_motor.pos_state.flag == POS2 && g_motor.pos_state.status == ARRIVED) //参数不为空，当前选中且到位
		{
			g_param.pos2.enable = 0;
			g_param.pos2.x_pos = 0;
			g_param.pos2.y_pos = 0;
			g_param.pos2.z_pos = 0;
			g_motor.pos_state.flag = NONE;
			g_motor.pos_state.status = NONE_ARRIVED;
		}
		else
		{
	
			g_param.pos2.enable = 1;
			g_param.pos2.x_pos = g_motor_x.pos;
			g_param.pos2.y_pos = g_motor_y.pos;
			g_param.pos2.z_pos = g_motor_z.pos;
			g_motor.pos_state.flag = POS2;
			g_motor.pos_state.status = ARRIVED;
		}
		param_save(&g_param);//将校验值存入eeprom
	}
}

/***************************************************************
* Name:   void pos3_long(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键3长按处理
***************************************************************/
void pos3_long(void)
{
	// 只执行一次，如果长按事件没有处理过
	if (!g_key[2].long_flag) 
	{
		printf("pos3_long\r\n");
		g_key[2].long_flag = true;  // 标记长按事件已经处理
		if(g_motor.pos_state.status == RUNNING)
		{
			return;
		}
		if(g_param.pos3.enable != 0 && g_motor.pos_state.flag == POS3 && g_motor.pos_state.status == ARRIVED) //参数不为空，当前选中且到位
		{
			g_param.pos3.enable = 0;
			g_param.pos3.x_pos = 0;
			g_param.pos3.y_pos = 0;
			g_param.pos3.z_pos = 0;
			g_motor.pos_state.flag = NONE;
			g_motor.pos_state.status = NONE_ARRIVED;
		}
		else
		{
			g_param.pos3.enable = 1;
			g_param.pos3.x_pos = g_motor_x.pos;
			g_param.pos3.y_pos = g_motor_y.pos;
			g_param.pos3.z_pos = g_motor_z.pos;
			g_motor.pos_state.flag = POS3;
			g_motor.pos_state.status = ARRIVED;
		}
		param_save(&g_param);//将校验值存入eeprom
	}
}


/***************************************************************
* Name:   void home_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键4单击处理
***************************************************************/
void home_single(void)
{
	printf("home_single %d %d\r\n", g_motor.pos_state.flag, g_motor.pos_state.status);
	if(g_motor.pos_state.status == RUNNING) //运作中，暂停
	{	
		g_motor.pos_state.flag = NONE;
		g_motor.pos_state.status = NONE_ARRIVED;
		g_motor_x.run_state = RUN_NULL;
		g_motor_y.run_state = RUN_NULL;
		g_motor_z.run_state = RUN_NULL;
		set_motor_stop(&g_motor_x);
		set_motor_stop(&g_motor_y);
		set_motor_stop(&g_motor_z);
	}
	else //停止状态
	{
		if(g_motor.pos_state.flag != HOME) //执行回home
		{
			g_motor.pos_state.flag = HOME;
			g_motor.pos_state.status = RUNNING;

			g_param.home.enable = 1;
			g_param.home.x_pos = g_motor_x.pos;
			g_param.home.y_pos = g_motor_y.pos;
			g_param.home.z_pos = g_motor_z.pos;
			if(g_motor.y_off)
			{
				g_motor.y_off_flag = true;
				g_motor.y_off = false;
			}
			/*4 ==  1000um/s 当前 一个脉冲5us 1000个5ms*/
			g_motor_x.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed);  // 1000个  发送  g_motor.return_speed / 4
			g_motor_y.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
			g_motor_z.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
			printf("motor_go_home: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

			if(g_motor_x.target_intervert <=	MININTERVER)
			{
				g_motor_x.target_intervert = MININTERVER;
			}
			if(g_motor_y.target_intervert <=	MININTERVER)
			{
				g_motor_y.target_intervert = MININTERVER;
			}
			if(g_motor_z.target_intervert <=	MININTERVER)	
			{
				g_motor_z.target_intervert = MININTERVER;
			}
			switch_go_home();
		}
		else // 已经在home位时，执行返回原点前位置
		{
			g_motor.pos_state.flag = HOME_BACK;
			g_motor.pos_state.status = RUNNING;
			if(g_motor.y_off)
			{
				g_motor.y_off_flag = true;
				g_motor.y_off = false;
			}

			/*4 ==  1000um/s 当前 一个脉冲5us 1000个5ms*/
			g_motor_x.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed);  // 1000个  发送  g_motor.return_speed / 4
			g_motor_y.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
			g_motor_z.target_intervert =  (float)(MOTOR_RATIO / g_motor.return_speed); 
			printf("motor_go_home_back: %.1f %.1f %.1f\r\n", g_motor_x.target_intervert, g_motor_y.target_intervert, g_motor_z.target_intervert);

			if(g_motor_x.target_intervert <=	MININTERVER)
			{
				g_motor_x.target_intervert = MININTERVER;
			}
			if(g_motor_y.target_intervert <=	MININTERVER)
			{
				g_motor_y.target_intervert = MININTERVER;
			}
			if(g_motor_z.target_intervert <=	MININTERVER)	
			{
				g_motor_z.target_intervert = MININTERVER;
			}
			if(g_motor.z_limit != 0  && (g_param.home.z_pos > (g_motor.z_limit * MOTOR_STEP)))
			{
				switch_goto_position(&g_motor_z, g_motor.z_limit * MOTOR_STEP);
			}
			else
			{	
				switch_goto_position(&g_motor_z, g_param.home.z_pos);
			}
			switch_goto_position(&g_motor_x, g_param.home.x_pos);
			switch_goto_position(&g_motor_y, g_param.home.y_pos);
	
		}
	}

}
/***************************************************************
* Name:   void fine_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键5单击处理
***************************************************************/
void fine_single(void)
{
	// 简化为两个主要状态切换，X_FINE也切换到FINE
	g_motor.gear_status = (g_motor.gear_status == FINE) ? X_FINE : FINE;
	printf("gear_status: %d\r\n", g_motor.gear_status);
}

/***************************************************************
* Name:   void coarse_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键7单击处理
***************************************************************/
void coarse_single(void)
{
	g_motor.gear_status = COARSE;
	printf("gear_status: %d\r\n", g_motor.gear_status);
}


/***************************************************************
* Name:   void fine_coarse_single(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键9单击处理
***************************************************************/
void fine_coarse_single(void)
{
	// 简化为两个主要状态切换，X_FINE也切换到FINE
	g_motor.gear_status = (g_motor.gear_status == FINE) ? COARSE : FINE;
	printf("gear_status: %d\r\n", g_motor.gear_status);
}

/***************************************************************
* Name:   void clean_key_long(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键6长按处理
***************************************************************/
void clean_key_long(void)
{
	print("clean_key_long\r\n");
	g_motor.clean_needle_flag = true;
  clean_mpz100(g_motor.clean_needle_flag);
}


/***************************************************************
* Name:   void clean_key_release(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键6释放处理
***************************************************************/
void clean_key_release(void)
{
	print("clean_key_release\r\n");
	g_motor.clean_needle_flag = false;
  clean_mpz100(g_motor.clean_needle_flag);
}

/***************************************************************
* Name:   void clean_key_double(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键6释放处理
***************************************************************/
void clean_key_double(void)
{
	print("clean_key_double\r\n");
	g_motor.clean_needle_flag = false;
  clean_mpz100(g_motor.clean_needle_flag);
}


/***************************************************************
* Name:   void joy_key_long(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键8长按处理
***************************************************************/
void joy_key_long(void)
{
	g_motor.control_release_flag = false;
	printf("joy_key_long\r\n");
}



/***************************************************************
* Name:   void joy_key_release(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键8释放处理
***************************************************************/
void joy_key_release(void)
{
	g_motor.control_release_flag = true;
	printf("joy_key_release\r\n");
}

/***************************************************************
* Name:   void joy_key_double(void)
* Input : void
* Output: void
* Return: void
* Author: mw
* Revise: V1.1
* Description: 按键8双击处理
***************************************************************/
void joy_key_double(void)
{
	printf("joy_key_double\r\n");
	g_motor.control_release_flag = true;	
	// 两个位置都有参数的情况
	if(g_param.pos1.enable && g_param.pos2.enable)
	{
		if(g_motor.pos_status_last == POS1)
		{
			// 检查是否可以执行pos2_single，只有可执行时才更新状态
			if(g_motor.pos_state.status != RUNNING 
				&& g_param.pos2.enable != 0 
				&& !(g_motor.pos_state.flag == POS2 && g_motor.pos_state.status == ARRIVED))
			{
				g_motor.pos_status_last = POS2;
			}
			pos2_single();
		}
		else
		{
			// 检查是否可以执行pos1_single，只有可执行时才更新状态
			if(g_motor.pos_state.status != RUNNING 
				&& g_param.pos1.enable != 0 
				&& !(g_motor.pos_state.flag == POS1 && g_motor.pos_state.status == ARRIVED))
			{
				g_motor.pos_status_last = POS1;
			}
			pos1_single();
		}
	}
	else if(g_param.pos1.enable)	// 只有POS1有参数的情况
	{
		pos1_single();
	}
	else if(g_param.pos2.enable)	// 只有POS2有参数的情况
	{
		pos2_single();
	}
	// 两个位置都没有参数，什么都不做
}
/*****************************************************************************
**                            End of File
******************************************************************************/

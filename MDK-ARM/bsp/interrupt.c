#include "interrupt.h"

struct keys key[4];
uint8_t hours,mints,secons;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM6)
	{
		key[0].key_sta = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0);
		key[1].key_sta = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1);
		key[2].key_sta = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2);
		key[3].key_sta = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
		
		for(int i = 0; i < 4; i++)
		{
			switch (key[i].judge_sta)
			{
				case 0:
				{
					if(key[i].key_sta == 0)
					{
						key[i].judge_sta = 1;
						key[i].key_time = 0;
					}
				}break;
				case 1:
				{
					if(key[i].key_sta == 0)
					{
						key[i].judge_sta = 2;
					}
				}break;
				case 2:
				{
					if(key[i].key_sta == 1)
					{
						key[i].judge_sta = 0;
						if(key[i].key_time < 200)
						{
							key[i].single_flag = 1;
						}
						else if(key[i].key_time >= 200)
						{
							key[i].long_flag = 1;
						}
					}
					else if(key[i].key_sta == 0)
					{
						key[i].key_time++;
					}
				}
			}
		}
	}
	if(htim->Instance == TIM7)
	{
		secons++;
		if(secons > 59)
		{
			mints++;
			secons = 0;
		}
		if(mints > 59)
		{
			hours++;
			mints = 0;
		}
	}
}

uint16_t crrl_val;
uint16_t ferq;

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM2)
	{
		crrl_val = __HAL_TIM_GetCounter(htim);
		ferq = (80000000/80)/crrl_val;
		__HAL_TIM_SetCounter(htim, 0);
		HAL_TIM_IC_Start(htim, TIM_CHANNEL_1);
	}
}


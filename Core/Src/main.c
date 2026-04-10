/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include "read_adc.h"
#include "interrupt.h"
#include "stdio.h"
#include "led.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
uint8_t view;
uint8_t para_selec_flag;
uint8_t sys_lock = 0;
uint16_t CF_recd,FS_para = 100,FR_para = 2000,XF_recd,DF_recd;
uint8_t CD_recd,DS_para = 1,DR_para = 80;
uint8_t yichang;
double volt_A,volt_B;
uint16_t n_DS,n_FS,n_max_DS,n_max_FS;
uint8_t yichang_recd_flag = 0;
uint8_t hours_recd,mints_recd,secons_recd;
uint16_t FS_para_temp;
uint8_t DS_para_temp;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
extern uint16_t ferq;
extern struct keys key[4];
extern uint8_t hours,mints,secons;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
void key_proc(void);
void lcd_proc(void);
void led_proc(void);
void pwm_proc(void);
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM6_Init();
  MX_TIM7_Init();
  /* USER CODE BEGIN 2 */
	HAL_TIM_Base_Start_IT(&htim6);
	HAL_TIM_Base_Start_IT(&htim7);
	HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
	LCD_Init();
	LCD_SetBackColor(Black);
	LCD_SetTextColor(White);
	LCD_Clear(Black);
	led_disp(0);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		key_proc();
		lcd_proc();
		led_proc();
		pwm_proc();
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV3;
  RCC_OscInitStruct.PLL.PLLN = 20;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void key_proc(void)
{
	if(key[0].single_flag == 1)
	{
		view++;
		if(view > 2)
			view = 0;
		if(view == 2)
		{
			para_selec_flag = 0;
			DS_para_temp = DS_para;
			FS_para_temp = FS_para;
//			FR_para_temp = FR_para;
//			DR_para_temp = DR_para;
		}
		if(view == 0)
		{
			if(FS_para > FR_para)
					FS_para = FS_para_temp;
			if(DS_para > DR_para)
					DS_para = DS_para_temp;
//			if(FR_para < 0)
//				FR_para = FR_para_temp;
//			if(DR_para > 100 || DR_para < 0)
//				DR_para = DR_para_temp;
		}
		LCD_Clear(Black);
		key[0].single_flag = 0;
	}
	if(key[1].single_flag == 1)
	{
		if(view == 2)
		{
			para_selec_flag++;
			if(para_selec_flag > 3)
			{
				para_selec_flag = 0;
			}
		}
		if(view == 0)
		{
			if(sys_lock == 0)
				sys_lock = 1;
			else if(sys_lock == 1)
				sys_lock = 0;
		}
		key[1].single_flag = 0;
	}
	if(key[2].single_flag == 1)
	{
		if(view == 2)
		{
			if(para_selec_flag == 0)
			{
				DS_para += 1;
			}
			if(para_selec_flag == 1)
			{
				DR_para += 10;
				if(DR_para > 100)
					DR_para = 100;
			}
			if(para_selec_flag == 2)
			{
				FS_para += 100;
			}
			if(para_selec_flag == 3)
			{
				FR_para += 1000;
			}
		}
		key[2].single_flag = 0;
	}
	if(key[3].single_flag == 1)
	{
		if(view == 2)
		{
			if(para_selec_flag == 0)
			{
				DS_para -= 1;
				if(DS_para <= 0)
					DS_para = 1;
			}
			if(para_selec_flag == 1)
			{
				DR_para -= 10;
				if(DR_para <= 0)
					DR_para = 10;
			}
			if(para_selec_flag == 2)
			{
				FS_para -= 100;
				if(FS_para <= 100)
				{
					FS_para = 100;
				}
			}
			if(para_selec_flag == 3)
			{
				FR_para -= 1000;
				if(FR_para <= 0)
				{
					FR_para = 1000;
				}
			}
		}
		key[3].single_flag = 0;
	}
	if(key[1].long_flag == 1)//����
	{
		if(view == 0)
		{
			hours = 0;
			mints = 0;
			secons = 0;
		}
		key[1].long_flag = 0;
	}
}

char text[20];
void lcd_proc(void)
{
	if(view == 0)
	{
		sprintf(text,"       PWM   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text,"   CF=%dHz   ",((n_FS * FS_para) + 1000));
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text,"   CD=%d%%   ",((n_DS * DS_para) + 10));
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text,"   DF=%dHz   ",ferq);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		if(sys_lock == 0)
			sprintf(text,"   ST=UNLOCK");
		else if(sys_lock == 1)
			sprintf(text,"   ST=LOCK  ");
		LCD_DisplayStringLine(Line6, (uint8_t *)text);
		sprintf(text,"   %d%dH%d%dM%d%dS   ",hours/10,hours%10,mints/10,mints%10,secons/10,secons%10);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
//		sprintf(text,"   VA=%.2fV   ",getADC(&hadc2));
//		LCD_DisplayStringLine(Line8, (uint8_t *)text);
//		sprintf(text,"   DF=%.2fV   ",getADC(&hadc1));
//		LCD_DisplayStringLine(Line9, (uint8_t *)text);
	}
	if(view == 1)
	{
		sprintf(text,"       RECD   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text,"   CF=%dHz   ",CF_recd);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text,"   CD=%d%%   ",CD_recd);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text,"   DF=%dHz   ",DF_recd);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		sprintf(text,"   XF=%dHz   ",XF_recd);
		LCD_DisplayStringLine(Line6, (uint8_t *)text);
		sprintf(text,"   %d%dH%d%dM%d%dS   ",hours_recd/10,hours_recd%10,mints_recd/10,mints_recd%10,secons_recd/10,secons_recd%10);
		LCD_DisplayStringLine(Line7, (uint8_t *)text);
	}
	if(view == 2)
	{
		sprintf(text,"       PARA   ");
		LCD_DisplayStringLine(Line1, (uint8_t *)text);
		sprintf(text,"   DS=%d%%   ",DS_para);
		LCD_DisplayStringLine(Line3, (uint8_t *)text);
		sprintf(text,"   DR=%d%%   ",DR_para);
		LCD_DisplayStringLine(Line4, (uint8_t *)text);
		sprintf(text,"   FS=%dHz   ",FS_para);
		LCD_DisplayStringLine(Line5, (uint8_t *)text);
		sprintf(text,"   FR=%dHz   ",FR_para);
		LCD_DisplayStringLine(Line6, (uint8_t *)text);
	}
}

void led_proc(void)
{
	uint16_t led_num;
	if(view == 0)
		led_num |= 0x01;
	if(sys_lock == 1)
		led_num |= 0x02;
	if(yichang == 1)
		led_num |= 0x04;
	led_disp(led_num);
}

void pwm_proc(void)
{
	if(sys_lock == 0 && view != 2)
	{
		volt_A = getADC(&hadc2);
		volt_B = getADC(&hadc1);
		double Va,Vb;
		n_max_DS = (DR_para - 10) / DS_para;
		Va = 3.3 / (n_max_DS + 1);
		n_DS = (uint16_t)(volt_A / Va);
		__HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_2,((n_DS * DS_para) + 10));
		
		n_max_FS = (FR_para - 1000) / FS_para;
		Vb = 3.3 / (n_max_FS + 1);
		n_FS = (uint16_t)(volt_B / Vb);
		__HAL_TIM_PRESCALER(&htim3,(800000 / ((n_FS * FS_para) + 1000)));
	}
	if(ferq - ((n_FS * FS_para) + 1000) > 1000 || ((n_FS * FS_para) + 1000) - ferq > 1000)
	{
		yichang = 1;
	}
	else 
	{
		yichang = 0;
		yichang_recd_flag = 0;
	}
	if(yichang == 1 && yichang_recd_flag == 0)
	{
		CF_recd = ((n_FS * FS_para) + 1000);
		CD_recd = ((n_DS * DS_para) + 10);
		DF_recd = ferq;
		if(ferq - ((n_FS * FS_para) + 1000) > 1000)
			XF_recd = ferq - ((n_FS * FS_para) + 1000);
		else if(((n_FS * FS_para) + 1000) - ferq > 1000)
			XF_recd = ((n_FS * FS_para) + 1000) - ferq;
		hours_recd = hours;
		mints_recd = mints;
		secons_recd = secons;
		yichang_recd_flag = 1;
	}
}

//void sys_time_proc(void)
//{
//	hours = sys_time % 60 % 60;
//	mints = sys_time % 60;
//	secons = sys_time - (hours * 3600)
//}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

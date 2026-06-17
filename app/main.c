#include <stdint.h>
#include "board.h"
#include "driver_timer.h"
#include "stm32f4xx.h"

int main(void)
{
	  // PF9 for TIM14_CH1
	
		board_lowlevel_init();
	
	  GPIO_InitTypeDef GPIO_InitStruct;
	  GPIO_StructInit(&GPIO_InitStruct);
	  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF; // as time clk src output
	  GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	  GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
	  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
	  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9;
	  GPIO_Init(GPIOF, &GPIO_InitStruct);
	
	  GPIO_PinAFConfig(GPIOF, GPIO_PinSource9, GPIO_AF_TIM14);
	
		RCC_ClocksTypeDef RCC_ClocksStruct;
		RCC_GetClocksFreq(&RCC_ClocksStruct);
	  
	  uint32_t apb1_timclk_freq_mhz = RCC_ClocksStruct.PCLK1_Frequency / 1000 / 1000 * 2;
	
		TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
		TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);		
	  TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	  TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	  TIM_TimeBaseInitStruct.TIM_Period = 1000 - 1;	  	  

		TIM_TimeBaseInitStruct.TIM_Prescaler = apb1_timclk_freq_mhz - 1;
		TIM_TimeBaseInit(TIM14, &TIM_TimeBaseInitStruct);

		TIM_OCInitTypeDef TIM_OCInitStruct;
		TIM_OCStructInit(&TIM_OCInitStruct);
		TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
		TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
		TIM_OCInitStruct.TIM_Pulse = 500 - 1;
		TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;
		TIM_OC1Init(TIM14, &TIM_OCInitStruct);
		
		TIM_OC1PreloadConfig(TIM14, TIM_OCPreload_Enable);
	  
		TIM_Cmd(TIM14, ENABLE);
	
	  uint32_t led1_pwm_duty = 500;
		int led1_pwm_duty_inc = 1;
	  while(1)
		{
		   cpu_delay(1000);
			
			 led1_pwm_duty += led1_pwm_duty_inc;
			 
			 if (led1_pwm_duty >= 1000 - 1 || led1_pwm_duty <= 0)
				 led1_pwm_duty_inc = -led1_pwm_duty_inc;
			 
			 TIM_SetCompare1(TIM14, led1_pwm_duty);
		}
}


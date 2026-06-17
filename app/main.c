#include <stdint.h>
#include <stdio.h>
#include "board.h"
#include "driver_timer.h"
#include "stm32f4xx.h"

static volatile uint16_t DutyCycle = 0;
static volatile uint32_t Frequency = 0;

int main(void)
{
	  // PF9 for TIM14_CH1
	
		board_lowlevel_init();	 

		usart_init(usart_1);
	
	  GPIO_InitTypeDef GPIO_InitStruct;
	  GPIO_StructInit(&GPIO_InitStruct);
	  GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF; // as time clk src output
	  GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
	  GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
	  GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
	  GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	  GPIO_Init(GPIOA, &GPIO_InitStruct);
		
	  GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_TIM3); // connect periph
	
		RCC_ClocksTypeDef RCC_ClocksStruct;
		RCC_GetClocksFreq(&RCC_ClocksStruct);
		uint32_t tim3_apb1_clk_hz = RCC_ClocksStruct.PCLK1_Frequency * 2ul; // TIM3 APB1 bus PCLK * 2
	
		TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
		TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);	
		TIM_TimeBaseInitStruct.TIM_Prescaler = (tim3_apb1_clk_hz / 1000ul / 1000ul) - 1;		// 0 is max freq  formular:Prescaler = (SystemClock / TargetClock) - 1  scale to 1MHz
	  TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
	  TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	  TIM_TimeBaseInitStruct.TIM_Period = 0xFFFF;		// max count	
		TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);
	
	
	  NVIC_InitTypeDef NVIC_InitStructure;
		NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
		
		TIM_ICInitTypeDef  TIM_ICInitStructure;
		TIM_ICStructInit(&TIM_ICInitStructure);
		TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
		TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
		TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
		TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
		TIM_ICInitStructure.TIM_ICFilter = 0x0;		
		TIM_PWMIConfig(TIM3, &TIM_ICInitStructure);
		
		TIM_SelectInputTrigger(TIM3, TIM_TS_TI1FP1);
		
		TIM_SelectSlaveMode(TIM3, TIM_SlaveMode_Reset);
		TIM_SelectMasterSlaveMode(TIM3,TIM_MasterSlaveMode_Enable);
		
		TIM_ITConfig(TIM3, TIM_IT_CC1, ENABLE);
		
		TIM_Cmd(TIM3, ENABLE);
		
		char str[100];
		while (1)
		{
			 cpu_delay(1000ul * 1000ul);
			 snprintf(str, sizeof(str), "freq: %lu, duty: %lu\n", Frequency, DutyCycle);
			 usart_write(usart_1, str);
		}
}

void TIM3_IRQHandler(void)
{
//	RCC_ClocksTypeDef RCC_ClocksStruct;
//	RCC_GetClocksFreq(&RCC_ClocksStruct);
//	uint32_t tim3_apb1_clk_hz = RCC_ClocksStruct.PCLK1_Frequency * 2ul;

  TIM_ClearITPendingBit(TIM3, TIM_IT_CC1);

	uint32_t ic1 = TIM_GetCapture1(TIM3) + 1;
  uint32_t ic2 = TIM_GetCapture2(TIM3) + 1;

  if (ic1 != 0)
  {
    DutyCycle = (ic2 * 100) / ic1;  
    Frequency = 1000ul * 1000ul  / ic1;   //tim3_apb1_clk_hz
  }
  else
  {
    DutyCycle = 0;
    Frequency = 0;
  }
}


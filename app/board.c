#include <stdio.h>
#include "stm32f4xx.h"
#include "led_desc.h"
#include "led.h"

void board_lowlevel_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
}

// LED1: PF9
// LED2: PF10

// #################### LED define #################### 
static struct led_desc led1_desc = {GPIOF, GPIO_Pin_9, Bit_RESET, Bit_SET};
static struct led_desc led2_desc = {GPIOF, GPIO_Pin_10, Bit_RESET, Bit_SET};

led_desc_t led1 = &led1_desc;
led_desc_t led2 = &led2_desc;


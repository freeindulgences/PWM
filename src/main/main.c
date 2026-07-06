#include "mcu_support_package/inc/stm32f10x.h"
#include <stdbool.h>

uint16_t prescaler=71;
uint16_t period=1000;

uint16_t count = 1000;
bool flag_overflow = true;

void init_PWM(void)
{
	TIM_OCInitTypeDef PWM;
	
	TIM_OCStructInit(&PWM);
		
	PWM.TIM_OCMode = TIM_OCMode_PWM1; //неинвертированный
	PWM.TIM_OutputState = TIM_OutputState_Enable;
	
	TIM_OC3Init(TIM3, &PWM);
}

void init_gpio(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitTypeDef  diodStruct;	
	
	diodStruct.GPIO_Mode = GPIO_Mode_AF_PP;// выход в режиме alternative push pull
	diodStruct.GPIO_Speed = GPIO_Speed_50MHz;
	diodStruct.GPIO_Pin = GPIO_Pin_8;
	
	GPIO_Init( GPIOC, &diodStruct);
}

void init_TIM(void)
{
	//тактирование таймера
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	
	//ремап
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_FullRemap_TIM3, ENABLE);
		
	TIM_TimeBaseInitTypeDef tim3;
	TIM_TimeBaseStructInit (&tim3);
		
	tim3.TIM_Period = period;
	tim3.TIM_Prescaler = prescaler;
	tim3.TIM_CounterMode = TIM_CounterMode_Up;
	
	TIM_TimeBaseInit(TIM3, &tim3);
	TIM3->CNT = 0;
	TIM_Cmd(TIM3, ENABLE);	
}	


void TIM3_IRQHandler(void)
{
	
	if (flag_overflow == true)//count==1000
	{
		count--;
		TIM_SetCompare1(TIM3, count);
		
		if (count == 0)
		{
			flag_overflow= false;
		}
	}	
	
	if(flag_overflow == false)//count==0
	{
		count++;
		TIM_SetCompare1(TIM3, count);
		
		if (count==1000)
			flag_overflow = true;
	}
	

	TIM_ClearFlag(TIM3, TIM_IT_Update);
}	


int main(void)
{  
	init_TIM();
	init_gpio();
	init_PWM();

	TIM_SetCompare1(TIM3, count);
	
	while(1)
	{		
		__disable_irq(); 
		
		TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
		
		NVIC_EnableIRQ(TIM3_IRQn);
		
		__enable_irq();
		
	}
	return 0;		
}





#ifdef USE_FULL_ASSERT

// эта функция вызывается, если assert_param обнаружил ошибку
void assert_failed(uint8_t * file, uint32_t line)
{ 
	/* User can add his own implementation to report the file name and line number,
	ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
	
	(void)file;
	(void)line;
	
	__disable_irq();
	while(1)
	{
		// это ассемблерная инструкция "отладчик, стой тут"
		// если вы попали сюда, значит вы ошиблись в параметрах вызова функции из SPL. 
		// Смотрите в call stack, чтобы найти ее
		__BKPT(0xAB);
	}
}

#endif

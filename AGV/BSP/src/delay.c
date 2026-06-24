#include "delay.h"

static uint8_t fac_us = 0;
static uint16_t fac_ms = 0;

void delay_init(void)
{
	// HAL库方式配置SysTick时钟：
	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK_DIV8);
	fac_us = SystemCoreClock / 8000000;
	fac_ms = fac_us * 1000;
}

void delay_ms(uint16_t nms)
{
	uint32_t temp;
	SysTick->LOAD = (uint32_t)nms * fac_ms;
	SysTick->VAL = 0x00;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	} while ((temp & SysTick_CTRL_ENABLE_Msk) && !(temp & SysTick_CTRL_COUNTFLAG_Msk));
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
	SysTick->VAL = 0x00;
}

void delay_us(uint32_t nus)
{
	uint32_t temp;
	SysTick->LOAD = nus * fac_us;
	SysTick->VAL = 0x00;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	} while ((temp & SysTick_CTRL_ENABLE_Msk) && !(temp & SysTick_CTRL_COUNTFLAG_Msk));
	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
	SysTick->VAL = 0x00;
}

void delay_nus(uint32_t nus)
{
	uint32_t temp;
	SysTick->LOAD = nus * fac_us;  // 装载微秒延时对应的计数值
	SysTick->VAL  = 0x00;          // 清空计数器
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;  // 启动定时器

	do
	{
		temp = SysTick->CTRL;
	} while ((temp & SysTick_CTRL_ENABLE_Msk) && !(temp & SysTick_CTRL_COUNTFLAG_Msk));

	SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk; // 关闭定时器
	SysTick->VAL  = 0x00;                      // 清空计数器
}
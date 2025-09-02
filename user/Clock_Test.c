#include "Clock_Test.h"
#include "at32f435_437.h"
#include <stdint.h>

uint32_t cycles;
uint32_t cycles_offset;
uint32_t Second_Counter;

void DWT_Startup()
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT = 0;          // 计数器清零
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;  // 使能周期计数
}

void System_Clock_Calculate(uint64_t System_Freq)
{
		cycles = DWT->CYCCNT;
		if(cycles - cycles_offset > System_Freq)
		{
			 Second_Counter += 1;
       cycles_offset += System_Freq;           // 更新上一次参考点
		}
}


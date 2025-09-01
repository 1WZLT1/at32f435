#include "system_at32f435.h"
#include "at32f435_437_crm.h"
#include "at32f435_437.h"

#include "core_cm4.h"

#define VECT_TAB_OFFSET 0x0

void SystemInit(void)
{
	#if defined (__FPU_USED) && (__FPU_USED == 1U)
  SCB->CPACR |= ((3U << 10U * 2U) |         /* set cp10 full access */
                 (3U << 11U * 2U)  );       /* set cp11 full access */
	#endif
	
	/*开启内部高速时钟*/
	CRM->ctrl_bit.hicken = 1;
	while(CRM->ctrl_bit.hickstbl	== 0);
	
	/*输入时钟选择*/
	CRM->cfg_bit.sclksel = 0;
	while(CRM->cfg_bit.sclksts	  != 0);
	
	/*关闭外部高速 + 关闭时钟失效检测使能 + 关闭PLL*/
	CRM->ctrl_bit.hexten   &= 0;
	CRM->ctrl_bit.hextstbl &= 0;
	CRM->ctrl_bit.hextbyps &= 0;
	CRM->ctrl_bit.cfden    &= 0;
	CRM->ctrl_bit.pllen    &= 0;
	
	/*关于所有外设时钟配置全部清除*/
	CRM->cfg    = 0;
	
	/*pllcfg默认值*/
	CRM->pllcfg = 0x00033002U;
	/*感觉是做关于内部时钟的清除分频操作*/
	CRM->misc1  = 0;
	/*把中断位初始化*/
	CRM->clkint = 0x009F0000U;
	
	#ifdef VECT_TAB_SRAM
  SCB->VTOR = SRAM_BASE  | VECT_TAB_OFFSET;  /* vector table relocation in internal sram. */
	#else
  SCB->VTOR = FLASH_BASE | VECT_TAB_OFFSET;  /* vector table relocation in internal flash. */
	#endif
}



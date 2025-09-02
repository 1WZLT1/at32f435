#include "at32F435_Init.h"

#include "at32f435_437.h"
#include "at32f435_437_crm.h"
#include "at32f435_437_pwc.h"


void SClock_Rest()
{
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
}

void PWC_Config()
{
	/*开时钟*/
	CRM->apb1en_bit.pwcen = 1;
	/*配置电压*/
	PWC->ldoov_bit.ldoovsel = 1;
}



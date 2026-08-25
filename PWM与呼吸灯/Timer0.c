#include "Timer0.h"
#include <reg52.h>

/**
  * @brief  定时100us模板
  * @param  无
  * @retval 无
  */
void Timer0Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x02;		//设置定时器模式，工作模式2（8位自动重装）
	TL0 = 0x9C;		//设置定时初始值
	TH0 = 0xFF;		//设置定时初始值100us
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
    ET0=1;
    EA=1;
    PT0=0;
}

/*void Timer0_Rountine(void) interrupt 1
{    
    static unsigned int cnt;
    cnt++;
    TL0 = 0x18;		
	TH0 = 0xFC;
    if(cnt>=1000){        
        cnt=0;

    } 
}*/
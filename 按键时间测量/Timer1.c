#include "Timer1.h"
#include <reg52.h>

/**
  * @brief  定时1s模板
  * @param  无
  * @retval 无
  */
void Timer0Init(void)		//1毫秒@12.000MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x02;		//设置定时器模式
	TL1 = 0x18;		//设置定时初始值
	TH1 = 0xFC;		//设置定时初始值
	TF1 = 0;		//清除TF0标志
	TR1 = 1;		//定时器0开始计时
    ET1=1;
    EA=1;
    PT1=0;
}

/*void Timer1_Rountine(void) interrupt 1
{    
    static unsigned int cnt;
    cnt++;
    TL1 = 0x18;		
	TH1 = 0xFC;
    if(cnt>=1000){        
        cnt=0;

    } 
}*/
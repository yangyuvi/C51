#include "external.h"
#include <reg52.h>

void InitInterrupt(void)
{
    IT0=1;//下降沿
    EX0=1;//允许外部中断1中断
    PX0=1;
    
    IT1=1;//下降沿
    EX1=1;//允许外部中断1中断
    EA=1;//中断总开关
    PX1=1;
}
/*void External0_Handler() interrupt 0
{
    LED1=~LED1;
}
void External1_Handler() interrupt 2
{
    LED2=~LED2;
}*/
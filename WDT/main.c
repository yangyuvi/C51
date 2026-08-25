#include <reg52.h>
#include "external.h"
#include "Delay.h"

sfr WDT_CONTR=0xE1;
sbit LED1=P2^4;
void main()
{
    InitInterrupt();
    WDT_CONTR=0x33;//初始化，溢出时间524.2ms
	while(1)
	{
        LED1=~LED1;
        WDT_CONTR|=0x10;
	}

}
void External0_Handler() interrupt 0
{
    Delay(2000);
}
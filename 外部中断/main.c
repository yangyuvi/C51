#include <reg52.h>
#include "external.h"

sbit LED1=P2^4;
sbit LED2=P2^5;

void main()
{
    InitInterrupt();
	while(1)
	{

	}

}

void External0_Handler() interrupt 0
{
    LED1=~LED1;
}
void External1_Handler() interrupt 2
{
    LED2=~LED2;
}
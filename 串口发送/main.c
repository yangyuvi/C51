#include <reg52.h>
#include "Delay.h"
#include "UART.h"

unsigned char sec;

void main()
{
    UartInit();
	while(1)
	{
        UartSendByte(sec);
        sec++;
        Delay(1000);
	}

}
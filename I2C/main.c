#include <reg52.h>
#include "AT24C02.h"
#include "Delay.h"
#include "Nixie.h"
#include "UART.h"

unsigned char Data;
void main()
{
    UartInit();
    AT24C02_WriteByte(1,13);
    Delay(5);
    Data=AT24C02_ReadByte(1);
    
    while(1)
	{
        UartSendByte(Data);   
        Delay(1000);
    } 
}
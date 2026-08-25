#include <reg52.h>
#include "UART.h"


void main()
{
    UartInit();
	while(1)
	{
       
	}

}
void UART_Routine() interrupt 4
{
    if(RI==1){
        P2=SBUF;
        UartSendByte(SBUF);
        RI=0;
    }
}
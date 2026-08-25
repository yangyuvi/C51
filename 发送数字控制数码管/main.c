#include <reg52.h>
#include "UART.h"
#include "Nixie.h"

static unsigned char arrBuffer[5];//接收缓存数组
    
void main()
{
    UartInit();
	while(1)
	{
       Nixie(1,arrBuffer[0]-48);//字符1-48=整型数字1
       Nixie(2,arrBuffer[1]-48);
       Nixie(3,arrBuffer[2]-48);
       Nixie(4,arrBuffer[3]-48);       
	}

}

void UART_Routine() interrupt 4
{
    static unsigned char s_icounter=0;//接收计数器

    arrBuffer[s_icounter]=SBUF;
    RI=0;
    
    if(arrBuffer[s_icounter]>='0'&&arrBuffer[s_icounter]<='z')        
    {
        s_icounter++;           
    }
    s_icounter%=4;//当s_icounter=4时清零
}
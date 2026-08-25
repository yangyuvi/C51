#include <reg52.h>
#include "UART.h"
#include "Key.h"
#include <string.h>

sbit led1=P2^4;
sbit led2=P2^5;

unsigned char arrString[]="Hello world";//定义需要发送的字符串
unsigned char KeyNum;
unsigned char i;//定义循环变量

void main()
{
    UartInit();
	while(1)
	{
//        KeyNum=Key();
//        if(KeyNum){
//            for(i=0;i<=12;i++){
//                UartSendByte(arrString[i]);
//            }
//        }
	}

}

void UART_Routine() interrupt 4
{
    static unsigned char s_icounter=0;//接收计数器
    static unsigned char arrBuffer[5];//接收缓存数组
    

    arrBuffer[s_icounter]=SBUF;
    RI=0;
    
    if(arrBuffer[s_icounter]>='0'&&arrBuffer[s_icounter]<='z')        
    {
        s_icounter++;           
    }
    //UartSendByte(arrBuffer[s_icounter-1]);
        
    if(s_icounter==4){
        s_icounter=0;
        if(strcmp(arrBuffer,"LED1")==0){
            led1=~led1;               
        }
        if(strcmp(arrBuffer,"LED2")==0){
            led2=~led2;               
        }
    }  
}
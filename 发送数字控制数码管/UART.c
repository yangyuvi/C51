#include "UART.h"
#include <reg52.h>

/**
  * @brief  串口初始化
  * @param  无
  * @retval 无
  */
void UartInit(void)		//4800bps@12.000MHz
{
	PCON |= 0x80;		//使能波特率倍速位SMOD
	SCON = 0x50;		//8位数据,可变波特率
	TMOD &= 0x0F;		//设置定时器模式
	TMOD |= 0x20;		//设置定时器模式
	TL1 = 0xF3;		//设置定时初始值
	TH1 = 0xF3;		//设置定时重载值
	ET1 = 0;		//禁止定时器%d中断
	TR1 = 1;		//定时器1开始计时
    EA=1;
    ES=1;
}

/**
  * @brief  串口发送一个字节数据
  * @param  一个字节数据Byte
  * @retval 无
  */
void UartSendByte(unsigned char Byte)
{
    SBUF=Byte;
    while(TI==0);
    TI=0;
}


/*串口接收数据模板
void UART_Routine() interrupt 4
{
    if(RI==1){
        
        RI=0;
    }
}
*/
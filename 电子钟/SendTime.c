#include "SendTime.h"
#include "UART.h"

/**
  * @brief  将表示星期的数字转化为字符串
  * @param  表示星期的数字
  * @retval 转化成的字符串
  */
unsigned char *TranWeek(unsigned char type)
{   
    unsigned char *CurrentWeek;
    switch (type)
{
    case 1:
        CurrentWeek="Mon";
        break;
    case 2:
        CurrentWeek="Tue";
		break;
	case 3:
        CurrentWeek="Wed";
		break;
	case 4:
        CurrentWeek="Thu";
		break;
    case 5:
        CurrentWeek="Fri";
		break;
    case 6:
        CurrentWeek="Sat";
		break;
    case 7:
        CurrentWeek="Sun";
		break;

	default:
		break;
}
    return CurrentWeek;
}
/**
  * @brief  将数据通过串口发送至电脑
  * @param  指向数据的指针
  * @retval 无
  */
void SendTime(unsigned char *CurrentTime)
{
    unsigned char *CurrentWeek;
    static unsigned char i;
    UartSendByte(2+48);
    UartSendByte(0+48);
    UartSendByte(2+48);
    UartSendByte(3+48);
    UartSendByte(45);//"2023-"
    for(i=0;i<10;i++){
        UartSendByte(CurrentTime[i]+48);
        if(i==5||i==7){
            UartSendByte(58); //(space)
        } 
        if(i==3||i==9){
            UartSendByte(32); //:
        } 
        if(i==1){
            UartSendByte(45); //-
        } 
    }
    CurrentWeek=TranWeek(CurrentTime[10]);
    for(i=0;i<3;i++){
        UartSendByte(CurrentWeek[i]);
    }
    UartSendByte(13); 
    UartSendByte(10);//回车加换行
}


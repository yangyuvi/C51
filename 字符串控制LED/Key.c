#include "Key.h"
#include "Delay.h"
#include <reg52.h>

/**
  * @brief  获取独立按键键码
  * @param  无
  * @retval 返回键码为1~3，若无则为0
  */
sbit KEY1=P3^2;
sbit KEY2=P3^3;
sbit KEY3=P3^4;
  
unsigned char Key()
{
    unsigned char KeyNumber=0;
    if(KEY1==0){Delay(20);while(KEY1==0);Delay(20);KeyNumber=1;}
    if(KEY2==0){Delay(20);while(KEY2==0);Delay(20);KeyNumber=2;}
    if(KEY3==0){Delay(20);while(KEY3==0);Delay(20);KeyNumber=3;}
    
    return KeyNumber;
}
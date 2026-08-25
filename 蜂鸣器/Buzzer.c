#include "Buzzer.h"
#include "Delay.h"
#include <reg52.h>
#include <intrins.h>

//位定义
sbit Buzzer=P1^0;
/**
  * @brief  蜂鸣器发声时长
  * @param  ms 发声时长
  * @retval 无
  */
void Buzzer_Time(unsigned int ms)
{
    static unsigned int i;
    for(i=0;i<ms;i++){
        Buzzer=~Buzzer;
        Delay(1); //500Hz
    }
}
/**
  * @brief  蜂鸣器延时函数,500us
  * @param  无
  * @retval 无
  */
void Buzzer_Delay500us()//1000Hz
{
	unsigned char i;
	_nop_();
	i = 247;
	while (--i);
}

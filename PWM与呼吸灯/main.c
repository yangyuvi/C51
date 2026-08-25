#include <reg52.h>
#include "timer0.h"
#include "Key.h"
#include "Nixie.h"

sbit LED1=P2^4;

static unsigned char Cnt1,Cnt2;//分别控制PWM周期与呼吸快慢
static unsigned char Compare=100;//调整亮度
static unsigned char Flag=0;//占空比减小或增加的标志
static unsigned int Time=100;
static unsigned char KeyNum;

void main()
{
    Timer0Init();  
	while(1){
        KeyNum=Key();
        if(KeyNum==1){
            Time+=5;
        }
        if(KeyNum==2){
            Time-=5;
        }
        Nixie(4,Time*10%10);
        Nixie(3,Time*10/10%10);
        Nixie(2,Time*10/100%10);
        Nixie(1,Time*10/1000);
    }

}
void Timer0_Rountine(void) interrupt 1
{    
    TL0 = 0x9C;		
    TH0 = 0xFF;
    
    Cnt1++;
    Cnt1%=100;//10ms清零
    
    Cnt2++;
    if(Cnt2>=Time)//Time/10 msCompare变化一次
    {
        Cnt2=0;
        if(Compare>=100&&Flag==1){
            Flag=0;
        }
        else if(Compare==0&&Flag==0){
            Flag=1;
        }
        if(Flag==1){
            Compare++;
        }
        else if(Flag==0){
            Compare--;
        }
    }
   
    if(Cnt1<Compare){
        LED1=0;
    }
    else{
        LED1=1;
    }
       
}
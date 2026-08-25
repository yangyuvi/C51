#include <reg52.h>
#include "Nixie.h"
#include "Timer0.h"

sbit BEEP=P1^0;
unsigned char sec=0;
unsigned char tsc=6;
void main()
{
    Timer0Init();
	while(1)
	{
        Nixie(4,sec);
        Nixie(3,tsc);
        if(sec==0&&tsc==0){
            TR0=0;
            BEEP=0;
        }
	}

}
void Timer0_Rountine(void) interrupt 1
{    
    static unsigned int cnt;
    cnt++;
    TL0 = 0x18;		
	TH0 = 0xFC;
    if(cnt>=1000){        
        cnt=0;
        if(sec>0){sec--;}
        else {tsc--;sec=9;}
    } 
}
#include <reg52.h>
#include "timer0.h"
#include <intrins.h>
#include "Key.h"

unsigned char KeyNum,LEDMode=0;

void main()
{
    P2=0x7F;
    Timer0Init();
	while(1)
	{
        KeyNum=Key();
        if(KeyNum){
            if(KeyNum==1){
                LEDMode++;
                if(LEDMode>=2){
                    LEDMode=0;
                }
            }
        }
	}
}

void Timer0_Rountine(void) interrupt 1
{    
    static unsigned int cnt;
    cnt++;
    TL0 = 0x18;		
	TH0 = 0xFC;
    if(cnt>=500){
        cnt=0;
        if(LEDMode==0){
            P2=_cror_(P2,1);
        }
        if(LEDMode==1){
            P2=_crol_(P2,1);
        }
    } 
}
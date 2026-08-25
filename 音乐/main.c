#include <reg52.h>
#include "Timer0.h"
#include "Delay.h"

sbit BEEP=P1^0;
unsigned int FreqTable[]={63628,63731,63835,63928,64021,64103,64185,64260,64331,64400,64463,64528,
                          64580,64633,64684,64732,64777,64820,64860,64898,64934,64968,65000,65030,
                          65058,65085,65110,65134,65157,65178,65198,65217,65235,65252,65268,65283,};
unsigned char Music[]={12,12,19,19,21,21,19,17,17,16,16,14,14,12,0xFF};
unsigned char FreqSelect,MusicSelect;
void main()
{
    Timer0Init();
	while(1)
	{
        if(Music[MusicSelect]!=0xFF){
            FreqSelect=Music[MusicSelect];
            MusicSelect++;
            Delay(500);
            TR0=0;
            Delay(5);
            TR0=1;
        }
        else{
            TR0=0;
            while(1);
        }
	}

}
void Timer0_Rountine(void) interrupt 1
{    
    TL0 = FreqTable[FreqSelect]/256;		
	TH0 = FreqTable[FreqSelect]%256;
    BEEP=~BEEP;
}
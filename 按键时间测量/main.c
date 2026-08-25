#include <reg52.h>
#include "Nixie.h"
#include "Delay.h"
#include "Timer0.h"

sbit KEY1=P3^2;

unsigned char sec=0;
unsigned char hms=0;
unsigned char tms=0;
unsigned char ms=0;
void main()
{
    Timer0Init();
    TR0=0;
	while(1)
	{
        if(KEY1==0){
            Delay(20);
            while(KEY1==0){
                TR0=1;  
                do{      
                    Nixie(1,sec);
                    Nixie(2,hms);
                    Nixie(3,tms);
                    Nixie(4,ms);                              
                }while(KEY1==0);   
                Delay(20);
            }
            
        }
	}
}  
        
	

void Timer0_Rountine() interrupt 1
{      
    TL0 = 0x18;		
	TH0 = 0xFC;
    if(ms>=10){ 
        if(tms>=10){
            if(hms>=10){
                sec++;
                hms=0;
                tms=0;
                ms=0;
            }
            else{hms++;tms=0;ms=0;}
        }
        else{tms++;ms=0;}
    }        
    else{ms++;}
}

#include <reg52.h>
#include "EEPROM.h"
#include "Delay.h"

sbit LED1=P2^4;
sbit LED2=P2^5;
sbit LED3=P2^6;
sbit KEY1=P3^2;
sbit KEY2=P3^3;
sbit KEY3=P3^4;

void main()
{
    P2=IAPByteRead(0x2000);
	while(1)
	{
        if(KEY1==0){
            Delay(20);
            if(KEY1==00){
                LED1=~LED1;
                while(KEY1==00);
                IAPSectorErase(0x2000);
                IAPByteWrite(0x2000,P2);
            }
        }
        if(KEY2==0){
            Delay(20);
            if(KEY2==00){
                LED2=~LED2;
                while(KEY2==00);
                IAPSectorErase(0x2000);
                IAPByteWrite(0x2000,P2);
            }
        }
        if(KEY3==0){
            Delay(20);
            if(KEY3==00){
                LED3=~LED3;
                while(KEY3==00);
                IAPSectorErase(0x2000);
                IAPByteWrite(0x2000,P2);
            }
        }
    }
}
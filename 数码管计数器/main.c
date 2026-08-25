#include <reg52.h>
#include "Nixie.h"
#include "Delay.h"

sbit KEY1=P3^2;

//0到99的计数
void main()
{
    unsigned char cnt=0;
    unsigned char num=0;   
    while(1){
        P2=0xEF;//1110 1111
        Delay(100);
        P2=0xDF;//1101 1111
        Delay(100);
        P2=0xBF;//1011 1111
        Delay(100);
        P2=0x7F;//0111 1111
        Delay(100);
        if(KEY1==0){
            Delay(20);
            while(KEY1==0);
            Delay(20);          
            
            do{                
                Nixie(3,num);
                Nixie(4,cnt);                              
            }while(KEY1==1);
            cnt++;
            if(cnt>=10){
                cnt=0;
                num++;
            }
            if(num>=10){
                num=0;
                cnt=0;
            }
        }
    }
}


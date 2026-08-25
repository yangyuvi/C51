#include <reg52.h>
sbit KEY1=P3^2;
sbit LED1=P2^4;


unsigned char LEDnum;
void Delay(unsigned int xms)		
{
	unsigned char i, j;
  while(xms){
    i = 2;
    j = 239;
    do
    {
      while (--j);
    } while (--i);
    xms--;
  }
}

void main()
{
 
    //LED1=0;
    P2=0xEF;
    while(1){
       
        if(KEY1==0){
            Delay(30);
            while(KEY1==0);
            Delay(30);
            
            //LED1=~LED1;
            LEDnum++;
            if(LEDnum>=4)
                LEDnum=0;
            P2=~(0x10<<LEDnum);
        }
    }
}
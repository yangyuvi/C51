#include <reg52.h>
#include "Key.h"
#include "Delay.h"
#include "Buzzer.h"


sbit Buzzer=P1^0;
unsigned char KeyNum;

void main()
{
    
	while(1)
	{
        KeyNum=Key();
        
        if(KeyNum){    
      
            Buzzer_Time(100); 
        }
       
	}

}
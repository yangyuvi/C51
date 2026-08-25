#include <reg52.h>
#include <intrins.h>
#include "Delay.h"
void main()
{
  while(1){
    //¥”1µΩ4“¿¥Œ…¡À∏
    P2=0xEF;//1110 1111
    Delay(100);
    P2=0xDF;//1101 1111
    Delay(100);
    P2=0xBF;//1011 1111
    Delay(100);
    P2=0x7F;//0111 1111
    Delay(100);
  }
}
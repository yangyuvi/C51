#include "Nixie.h"
#include <reg52.h>
#include "Delay.h"

unsigned char NixieTable[]={0x03,0x9F,0x25,0x0D,0x99,0x49,0x41,0x1F,0x01,0x09};

/**
  * @brief  在数码管任意位置显示任意数字（0~9）
  * @param  数码管位置，要显示的数字
  * @retval 无
  */

void Nixie(unsigned char Location,Number)
{
    
    switch(Location)
    {
        case 1:seg1=0;seg2=1;seg3=1;seg4=1;break;
        case 2:seg2=0;seg1=1;seg3=1;seg4=1;break;
        case 3:seg3=0;seg1=1;seg2=1;seg4=1;break;
        case 4:seg4=0;seg1=1;seg2=1;seg3=1;break;
    }
    P0=NixieTable[Number];
    Delay(1);
    P0=0xFF;
}
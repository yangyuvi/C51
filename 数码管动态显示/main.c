#include <reg52.h>

sbit seg1=P2^3;
sbit seg2=P2^2;
sbit seg3=P2^1;
sbit seg4=P2^0;

unsigned char NixieTable[]={0x03,0x9F,0x25,0x0D,0x99,0x49,0x41,0x1F,0x01,0x09};
void Delay(unsigned int xms);
void Nixie(unsigned char Location,Number);
void main()
{
    while(1){
        Nixie(1,9);
        Nixie(2,7);
        Nixie(3,4);
        Nixie(4,6);
    }
}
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

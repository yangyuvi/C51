#include <Delay.h>

void Delay(unsigned int xms)		
{
    static unsigned char i, j;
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
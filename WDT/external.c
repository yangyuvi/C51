#include "external.h"
#include <reg52.h>

void InitInterrupt(void)
{
    IT0=1;
    EX0=1;
    PX0=1;//高优先级
    EA=1;//中断总开关
}


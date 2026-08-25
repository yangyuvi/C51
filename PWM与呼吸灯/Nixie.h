#ifndef _NIXIE_H_
#define _NIXIE_H_
#include <reg52.h>

sbit seg1=P2^3;
sbit seg2=P2^2;
sbit seg3=P2^1;
sbit seg4=P2^0;


void Nixie(unsigned char Location,Number);

#endif
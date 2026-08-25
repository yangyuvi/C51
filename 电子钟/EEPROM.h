#ifndef _EEPROM_H_
#define _EEPROM_H_

//¶¨Òå¼Ä´æÆ÷
sfr ISP_DATA =0xE2;
sfr ISP_ADDRH=0xE3;
sfr ISP_ADDRL=0xE4;
sfr ISP_CMD  =0xE5;
sfr ISP_TRIG =0xE6;
sfr ISP_CONTR=0xE7;

void IAPArrayRead(unsigned int addr,unsigned char* CurrentTime,unsigned char length);
void IAPArrayWrite(unsigned int addr,unsigned char *CurrentTime,unsigned char length);

#endif
#include "EEPROM.h"


/**
  * @brief  对IPA功能触发
  * @param  无
  * @retval 无
  */
static void IAPTrigger()
{
    ISP_TRIG=0x46;
    ISP_TRIG=0xB9;
}

/**
  * @brief  对IAP功能禁用
  * @param  无
  * @retval 无
  */
static void IAPDisable()
{
    ISP_CONTR=0x00;
    ISP_CMD=0x00;
    ISP_TRIG=0x00;
}

/**
  * @brief  按字节读取指定扇区数据
  * @param  需要执行读取操作的扇区地址addr
  * @retval 读取到的一个字节数据
  */
unsigned char IAPByteRead(unsigned int addr)
{
    unsigned char dat;
    ISP_CONTR=0x81;
    ISP_CMD=0x01;    
    ISP_ADDRL=addr;
    ISP_ADDRH=addr>>8;
    IAPTrigger();
    dat=ISP_DATA;
    IAPDisable();
    return dat;
}

/**
  * @brief  按字节写入指定扇区
  * @param  需要执行写入操作的扇区地址
  * @param  需要写入的数据dat
  * @retval 无
  */
void IAPByteWrite(unsigned int addr,unsigned char dat)
{
    ISP_CONTR=0x81;
    ISP_CMD=0x02;
    ISP_ADDRL=addr;
    ISP_ADDRH=addr>>8;
    ISP_DATA=dat;
    IAPTrigger();
    IAPDisable();
}

/**
  * @brief  擦除指定扇区
  * @param  需要执行擦除操作扇区的地址addr
  * @retval 无
  */
void IAPSectorErase(unsigned int addr)
{
    ISP_CONTR=0x81;
    ISP_CMD=0x03;
    ISP_ADDRL=addr;
    ISP_ADDRH=addr>>8;
    IAPTrigger();
    IAPDisable();
}

/**
  * @brief  按数组读取指定扇区数据
  * @param  需要执行读取操作的扇区地址addr
  * @param  存放所读取数据的数组的指针
  * @param  用于存放读取出的数据的数组长度length
  * @retval 无
  */
void IAPArrayRead(unsigned int addr,unsigned char* CurrentTime,unsigned char length)
{
    unsigned char j;
    if((IAPByteRead(addr+8*length))==0x5a){//判断标志
        for(j=0;j<length;j++){//通过循环将扇区的数据读出
            CurrentTime[j]=IAPByteRead(addr+8*j);//(char型为)8bit=1B
        } 
    }
}

/**
  * @brief  按数组写入指定扇区数据
  * @param  需要执行写入操作的扇区地址addr
  * @param  要写入数据的数组的指针
  * @param  要写入数据的数组的长度
  * @retval 无
  */
void IAPArrayWrite(unsigned int addr,unsigned char *CurrentTime,unsigned char length)
{
    unsigned char j;
    IAPSectorErase(addr);
    for(j=0;j<length;j++){              
        IAPByteWrite(addr+8*j,CurrentTime[j]);
    }
    IAPByteWrite(addr+8*length,0x5a);//结束标志
}

#include "EEPROM.h"
#include <reg52.h>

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
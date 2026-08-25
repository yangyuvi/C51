#include <reg52.h>
#include "UART.h"
#include "Timer0.h"
#include "clock.h"
#include "CalTime.h"
#include "SendTime.h"
#include "Nixie.h"
#include "Key.h"
#include "EEPROM.h"

sbit BEEP=P1^0;

unsigned char Mode=0;           //Mode=0时显示时间，Mode=1显示日期，Mode=2时可以设定闹钟

unsigned char CurrentTime[11]={0,7,2,5,1,3,5,9,5,2,2};
unsigned char KeyNum;
unsigned char SecFlag;

unsigned char BeepTime[6]={0};
unsigned char SelFlag=0;                              //选择标志位
unsigned char BeepFlag=0;                                   //闹钟开启标志位

unsigned char i,j;//循环变量

void main()
{
    IAPArrayRead(0x2000,CurrentTime,11);//读取数据
    
    UartInit();
    Timer0Init();
    
	while(1)
	{      
        KeyNum=Key();
        if(KeyNum==3){
            Mode++;
            BEEP=1;
            if(Mode>=3){
                Mode=0;  
            }
        }
        
        if(SecFlag==1){
            SecFlag=0;
            
            CalTimeVal(CurrentTime);
            SendTime(CurrentTime);
            
            
            P2=0xEF<<i;//1110 1111        
            if(i<3){           
                i++;
            }
            else{i=0;}
           
            IAPArrayWrite(0x2000,CurrentTime,11);//写入数据（包括擦除）
        }
        if(Mode==0){               
            Nixie(1,CurrentTime[4]);
            Nixie(2,CurrentTime[5]);
            Nixie(3,CurrentTime[6]);
            Nixie(4,CurrentTime[7]);
            }                     
        else if(Mode==1){
            Nixie(1,CurrentTime[0]);
            Nixie(2,CurrentTime[1]);
            Nixie(3,CurrentTime[2]);
            Nixie(4,CurrentTime[3]);
        }
        else if(Mode==2){
           
            if(KeyNum==1){
                SelFlag++;
                SelFlag%=4;
                BeepFlag=1;
            }
            if(KeyNum==2){
                SetClock(BeepTime,SelFlag);
            }
            Nixie(1,BeepTime[0]);
            Nixie(2,BeepTime[1]);
            Nixie(3,BeepTime[2]);
            Nixie(4,BeepTime[3]);  
        }
        
     
        for(j=0;j<6;j++){
            if(BeepTime[j]!=CurrentTime[j+4]){
                break;
            }
            if(j==5&&BeepFlag==1){
                BEEP=0;
                BeepFlag=0;
            }
        }       
	}
}

void Timer0_Rountine(void) interrupt 1
{    
    static unsigned int cnt; 
    cnt++;
    TL0 = 0x18;		
	TH0 = 0xFC;
    if(cnt>=1000){        
        cnt=0;
        SecFlag=1;       
    } 
}

void UART_Routine() interrupt 4
{   
    if(RI==1){
        static unsigned char s_icounter=0;//接收计数器
        static unsigned char arrBuffer[12];//接收缓存数组
      
        arrBuffer[s_icounter]=SBUF;
        RI=0;
    
        if(arrBuffer[0]!='c'){
            CurrentTime[s_icounter]=arrBuffer[s_icounter]-48;          
        }
        
        else if(s_icounter==4){
            BeepFlag=1;
            for(s_icounter=0;s_icounter<5;s_icounter++){
                BeepTime[s_icounter]=arrBuffer[s_icounter+1]-48;
            }
        }
        
        if(arrBuffer[s_icounter]>='0'&&arrBuffer[s_icounter]<='z')        
        {
            s_icounter++;           
        }    
    }
}






#include "clock.h"

/**
  * @brief  设定闹钟模块
  * @param  要设的闹钟的指针
  * @param  时针或分针的高位或低位
  * @retval 无
  */
void SetClock(unsigned char *BeepTime,unsigned char SelFlag)
{
    if(SelFlag==0){
        BeepTime[0]++;			//时针高位不得破2
        BeepTime[0]%=3;        
    }
    else if(SelFlag==1){
        if(BeepTime[0]==2){	//时针高位为2时，低位不得破3
            BeepTime[1]++;
            BeepTime[1]%=4;
        }
        else {
            BeepTime[1]++;
            BeepTime[1]%=10;
        }
    }
    else if(SelFlag==2){   
        BeepTime[2]++;         //分针高位不得破5
        BeepTime[2]%=6;
    }
    else if(SelFlag==3){
		BeepTime[3]++;
		BeepTime[3]%=10;	                    //分针低位不得破9(flag==4)
    }
}
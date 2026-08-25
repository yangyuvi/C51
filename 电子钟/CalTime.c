#include "CalTime.h"

MonthTable[12]={31,28,31,30,31,30,31,31,30,31,30,31};
/**
  * @brief  计算一秒后的年月日分秒星期
  * @param  表示当前的时间数组的指针
  * @retval 无
  */
void CalTimeVal(unsigned char* p)
{
    if(p[9]>=9){//sec秒低位等于9时，进位
        p[9]=0;
        if(p[8]>=5){//sec高位等于5
            p[8]=0;
            if(p[7]>=9){//min等于9
                p[7]=0;
                if(p[6]>=5){//min高等于5
                    p[6]=0;
                    if(p[5]>=9){//*9hour59min
                        p[5]=0;
                        p[4]++;                     
                    }
                    else if(p[5]>=3&&p[4]>=2){//23hour59min(一天过后)
                        p[5]=0;
                        p[4]=0;
                       
                        p[10]=1+p[10]%7;//星期加1
                        
                        if((p[2]*10+p[3])>=MonthTable[p[0]*10+p[1]-1]){//当天是本月最后一天
                            if(p[1]>=9){//若为9月
                                p[1]=0;
                                p[0]++;
                            }
                            else{p[1]++;}
                            p[2]=0;
                            p[3]=0;
                        }
                        if(p[3]>=9){
                            p[3]=0;
                            p[2]++;
                        }
                        else{p[3]++;}//day++
                    }
                    else{p[5]++;}
                }
                else{p[6]++;}
            }
            else{p[7]++;}
        }
        else{p[8]++;}
    }
    else{p[9]++;}
}
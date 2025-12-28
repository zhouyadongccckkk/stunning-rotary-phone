#ifndef _RTC_H
#define _RTC_H


#include "datatype.h"


//************************************************************//
//硬件相关定义
//************************************************************//
#define BKP_RTCCONFIGFLAG BKP_DATA_41  //保存RTC配置标志的寄存器




//----------------------日期时间结构定义---------------------------
typedef  struct  TimeStruct 
{          
	Uint8    Year;      				//年是一个字节，00-99
	Uint8    Month;       
	Uint8    Day;
	Uint8    Week;
	Uint8    Hour;
	Uint8    Minute;       
	Uint8    Second;
	Uint8    By;
	Uint16   Msecond;
}TimeStructType;



//************************************************************//
//宏定义
//************************************************************//
#define RTCCONFIGFLAG 0x5A5A



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void RTCConfig(void);
extern Uint8 Check_TimeValide(TimeStructType timevalue);
extern TimeStructType RTC_ReadTime(void);
extern Uint8 RTC_WriteTime(TimeStructType temptime);




#endif

#ifndef _TIMERPROCESS_H
#define _TIMERPROCESS_H

#include "datatype.h"



//定时器时间结构体
typedef struct
{
    Uint32 XmsTick; //毫秒
    Uint32 XsTick; //秒
    
}TimerCountStruct;




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Timer_1ms_Handle(void);
extern void Timer_Second_Handle(void);


#endif

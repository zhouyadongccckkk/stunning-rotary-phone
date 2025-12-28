#ifndef _LED_H
#define _LED_H


#include "datatype.h"


#define RUNLEDDELAY 500
#define LORATXLEDDELAY 500


//计时结构体
typedef struct
{
    Uint32 RunLedDelay_ms; //运行灯延时
    Uint32 LoraTxLedDelay_ms; // LORA发送灯延时
}LedTimeCountStruct;


//灯运行状态结构体
typedef struct
{
    Uint8 LoraRunFlag;  //0-灭  1-亮
    
}LedRunStateStruct;

//状态
enum LedRunState
{
    LedState_STOP = 0, //灭
    LedState_RUN = 1, //亮
};


//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void LedProcess(void);



#endif

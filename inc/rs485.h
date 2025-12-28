#ifndef _RS485_H
#define _RS485_H

#include "ringbuffer.h"


#define RS485_RXWAITDEALYMAX 1000 //接收最大延时，单位ms


//RS485计时结构体
typedef struct
{
    Uint32 RS485_RxWaitDelay_ms; //接收等待延时
   
}RS485TimeCountStruct;





//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void RS485TaskProcess(void);
extern void RS485SendPrintData(Uint8 *buf, Uint32 buflen);



#endif

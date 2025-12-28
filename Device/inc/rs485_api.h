#ifndef _RS485_API_H
#define _RS485_API_H


#include "datatype.h"
#include "ringbuffer.h"


//************************************************************//
//硬件相关定义
//************************************************************//
#define RS485_RXTX_RCU RCU_GPIOC
#define RS485_RXTX_GPIO GPIOC
#define RS485_RXTX_PIN GPIO_PIN_11



//************************************************************//
//宏定义
//************************************************************//
//模式
enum RS485ModeList
{
    RS485MODE_RX = 0, //接收
    RS485MODE_TX = 1, //发送
};




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Rs485DeviceInit(void);
extern void RS485SetTxRxMode(Uint8 mode);
extern void RS485StartSendData(CUART *uartbuf);




#endif

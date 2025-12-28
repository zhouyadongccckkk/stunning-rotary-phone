#ifndef _RINGBUFFER_H
#define _RINGBUFFER_H

#include "datatype.h"

#define UART_DATA_BUFF_COUNT 		800
typedef struct
{
	u8  Data[UART_DATA_BUFF_COUNT];		//环形缓冲区数据
	u32 P_Write;    					//环形缓冲区写指针位置
	u32 P_Read;    						//环形缓冲区读指针位置
	u32 DataLength;      				//接收到数据的长度
}CRingBuff;


typedef struct
{
	u16 	  	DeviceAddr;		//子设备地址
	u8          SendState;  	//串口发送状态：0-未发送，1-发送中
	CRingBuff 	TxBuff;			//发送缓冲区
	CRingBuff 	RxBuff;			//接收缓冲区
}CUART;




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void PutDataToRingBuff(CRingBuff *pRingBuff, Uint8 *srcbuf, Uint32 buflen);
extern Uint32 RingBufferPointAddOne(Uint32 point, Uint32 bufmaxlen);
extern Uint32 GetRingBuffDataLength(CRingBuff *pRingBuff);



#endif

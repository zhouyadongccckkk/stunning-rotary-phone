#ifndef _EXTENDPROTOCOL_H
#define _EXTENDPROTOCOL_H

#include "datatype.h"
#include "ringbuffer.h"

#define EXTPROTOCOL_STARTDATA 0x68 //起始数据



//扩展协议帧头结构体
#define EXTPROTOCOL_HEADLEN  18   //扩展协议头长度
typedef struct
{
    Uint8 HeaderH; //报头
    Uint8 HeaderL; //报头
    Uint8 Type; //预留
    Uint8 RelayInfo; //中继信息
    Uint16 RelayAddr[3]; //中继地址
    Uint16 DstAddr; //目的地址
    Uint16 SrcAddr; //源地址
    Uint16 DataLen; //数据长度
    Uint16 CRC; // CRC
}ExtProtocolHeadStruct;

//扩展协议帧头地址
enum ExtProtocolHeadAddr
{
    ADDR_HeaderH      = 0,
    ADDR_HeaderL      = 1,
    ADDR_Type         = 2,
    ADDR_RelayInfo    = 3,
    ADDR_RelayAddr1   = 4,
    ADDR_RelayAddr2   = 6,
    ADDR_RelayAddr3   = 8,
    ADDR_DstAddr      = 10,
    ADDR_SrcAddr      = 12,
    ADDR_DataLen      = 14,
    ADDR_CRC          = 16,
 
};





//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern Uint8 ExtProtocol_FrameProcess(Uint8 devaddr, Uint16 moduleaddr, CRingBuff *pRingBuff, Uint8 *dstbuf, Uint32 *dstbuflen);





#endif

#ifndef _LORA_H
#define _LORA_H

#include "datatype.h"
#include "ringbuffer.h"


#define LORA_RXWAITDELAYMAX 5000  //接收最大延时时间，单位ms


//LORA模块默认工作参数
#define LORAPARA_SPED  0x19
#define LORAPARA_OPTION 0x00



//LORA模块的工作参数结构体
struct LoraSpedStruct
{
    Uint8 SkySpeed:3;
    Uint8 BaudRate:3;
    Uint8 CheckBit:2;
};
union LoraSpedUnion
{
    Uint8 All;
    struct LoraSpedStruct Bit;
};

struct LoraOptionStruct
{
    Uint8 TransPower:2;
    Uint8 FEC:1;
    Uint8 WireWeakTime:3;
    Uint8 IOMode:1;
    Uint8 TransMode:1;
};
union LoraOptionUnion
{
    Uint8 All;
    struct LoraSpedStruct Bit;
};


struct LoraWorkParaStruct
{
    Uint8 AddrH;
    Uint8 AddrL;
    union LoraSpedUnion Sped;
    Uint8 Chan;
    union LoraOptionUnion Option;
};

#define LORAWORKPARA_BUFLEN 5 //工作参数长度
typedef union
{
    Uint8 Buf[LORAWORKPARA_BUFLEN];
    struct LoraWorkParaStruct Group;
}LoraWorkParaUnion;


//状态标志结构体
typedef struct
{
    Uint8 RunMode;//运行模式
    
    Uint8 LoraVersion[4]; //模块版本号
    Uint8 WorkPara[LORAWORKPARA_BUFLEN]; //工作参数
    
    Uint8 FreeState;//空闲状态  当空闲标志保持一段时间后置位空闲状态 FALSE--繁忙  TRUE--空闲
    Uint8 Freeflag; //空闲标志   FALSE--繁忙  TRUE--空闲
    Uint16 FreeflagCount;//空闲标志计数
    
    Uint8 HeadDataValidFlag; //帧头数据有效标志,  FALSE--无效   TRUE--有效
        
}LoraStateFlagStruct;


//参数结构体
typedef struct
{
    Uint16 LoraAddr; //地址
    Uint16 LoraChannel; //通道
    Uint16 LoraDstAddr; //目标地址
    Uint16 LoraDstChannel; //目的信道
}LoraParaStruct;


//初始化结构体
typedef struct
{
    Uint8 InitFlag; //初始化标志 0--没有初始化     1--初始化完成 
    Uint8 Step; //初始化步骤
    Uint16 Msecond; //毫秒计数
}LoraInitStruct;


//时间计时结构体
typedef struct
{   
    Uint32 RxWaitDelay_ms; //接收延时计时    

}LoraTimeCountStruct;



//************************************************************//
//宏定义
//************************************************************//
//LORA模式
enum LoraModeList
{
    LORA_MODE_TRANSMITE = 0, 
    LORA_MODE_RSSI = 1,
    LORA_MODE_CONFIG = 2,
    LORA_MODE_SLEEP = 3,
};

#define LORA_SETMODE LORA_MODE_CONFIG //设置模式
#define LORA_WORKMODE LORA_MODE_TRANSMITE //工作模式



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void LoraParaConfig(void);
extern void LoraTaskProcess(void);
extern void LoraFreeStateCountTimeProc(void);




#endif

#ifndef _YXHANDLE_H
#define _YXHANDLE_H

#include "datatype.h"
#include "historydata.h"


#define OUTYX_CHECKDELAY  10  //外部遥信消抖延时


//遥信定义
struct OutYXStruct
{
    Uint16 OutYX1:1; //外部遥信1
    Uint16 OutYX2:1; //外部遥信2
    Uint16 Reserve:6;
    
    Uint16 YX1Action:1; //外部遥信1动作
    Uint16 YX2Action:1; //外部遥信2动作
    Uint16 Reserve1:6;
};
union OutYxUnion
{
    Uint16 All;
    struct OutYXStruct Bit;
};

struct BhYXStruct
{
    Uint16 Fault:1; //故障
    Uint16 Warn:1; //告警
    Uint16 OverVoltage:1; //过压
    Uint16 LowVoltage:1; //低压
    
    Uint16 BreakPhase:1; //断相
    Uint16 Reserve1:11;
};
union BhYXUnion
{
    Uint16 All;
    struct BhYXStruct Bit;
};

struct SysYXStruct
{
    Uint16 DbgMode:1; //调试模式
    Uint16 LoraHaveSOEFlag:1; //LORA有SOE需要读取
    Uint16 Reserve1:14;
};
union SysYXUnion
{
    Uint16 All;
    struct SysYXStruct Bit;
};

struct AllYXStruct
{
    union OutYxUnion OutYX; //外部遥信
    union BhYXUnion BhYX; //保护遥信
    union SysYXUnion SysYX; //系统遥信
};

#define AllYxNum 3
typedef union
{
    Uint16 IntBuf[AllYxNum];
    struct AllYXStruct Group;
}AllYXUnion;


typedef enum 
{
    //外部遥信
    YX_OutYX1 = 0,
    YX_OutYX2 = 1,
    
    YX_YX1Action = 8,
    YX_YX2Action = 9,
    
    
    //保护遥信
    YX_Fault = 16,
    YX_Warn = 17,
    YX_OverVoltage = 18,
    YX_LowVoltage = 19,
    YX_BreakPhase = 20,
    
    
    //系统遥信
    YX_DbgMode = 32,
    YX_LoraHaveSOEFlag = 33,
    

}AllYxType;


//遥信变位SOE结构体
typedef struct OutYXScanStruct
{
	Uint16  	   OutYxFlag;			//外部遥信，临时变位标志
	Uint16  	   XdCount[16];		    //外部遥信消抖计时
	Uint16  	   YX_Delay;		    //外部遥信消抖计时
}OutYXScanStructType;


//外部遥信初始状态结构
struct OutYxInitStateStruct
{
    Uint32 Yx1:1; //遥信1
    Uint32 Yx2:1; //遥信2
    
    Uint32 Reserve:30;
};
typedef union
{
    Uint32 All;
    struct OutYxInitStateStruct Bit;
}OutYxInitStateUnion;


//外部遥信配置结构体
typedef struct
{
    Uint16 Yx1; //遥信1
    Uint16 Yx2; //遥信2

}OutYxConfigStruct;





//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Yx_AllDataInit(void);
extern void Yx_PowerOnInit(void);
extern void AllYxTotalHandle(void);
extern void SoeRecordProc(void);
extern void EventRecordProc(void);
extern SOERecordStruct GetLoraCurentSoeRecord(void);






#endif

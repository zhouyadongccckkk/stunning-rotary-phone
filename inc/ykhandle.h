#ifndef _YKHANDLE_H
#define _YKHANDLE_H

#include "datatype.h"
#include "historydata.h"

//出口序号
enum ExportNumber
{
    EXPORTtNUM_1 = 0,
    
};

//出口命令
enum ExprotCmdType
{
    EXPROTCMD_NONE = 0, //无
    EXPROTCMD_TRIP = 1, //跳闸
    EXPROTCMD_CLOSE = 2, //合闸
};


//出口命令结构体
#define EXPORTMAXNUM 1 //出口最大个数
#define EXPORTCMDBUF_MAXNUM 10 //出口命令BUF最大个数
typedef struct
{
    Uint8 CmdFlag;  //命令标志, TRUE-有命令， FALSE-没有命令
    Uint8 CmdBuf[EXPORTCMDBUF_MAXNUM]; 
    Uint8 PWrite;
    Uint8 PRead;
}ExportCTLStruct;


//出口状态结构体
typedef struct
{
    Uint8 DOStateFlag; //出口状态 0-无  1-已经动作
    Uint8 DOPulseFlag; //脉冲输出标志
    Uint16 DOPulseDelayCount_ms; //脉冲延时计数
}ExprotStateStruct;


//遥控命令操作标志
typedef struct
{
    Uint8 InitAllData:1; //初始化所有数据
    Uint8 InitPara:1; //初始化参数
    Uint8 ClearHistoryData:1; //清零历史数据
    Uint8 ClearCoeff:1; //初始化通道系数
    
    Uint8 Reserve:4;    
}YKCmdFlagStruct;




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Export_Init(void);
extern void ReceiveExportCTL(Uint8 exportnum, Uint8 cmd);
extern void ExportTotalHandle(void);
extern void YKCmdProc(void);
extern void ReceiveYKCmd(Uint16 point, Uint16 data);
extern void YkRecordProc(void);



#endif

#ifndef _HISTORYDATA_H
#define _HISTORYDATA_H

#include "datatype.h"
#include "parameter.h"


//历史记录索引
#define HISTORYINDEX_LENGTH 4 //索引长度
typedef struct 
{	
	Uint16    	            ReportAll;			    //最大数量
	Uint16   	            CurrentRead;			//当前写地址的偏移
}HistoryIndexStruct;


//SOE记录结构体
#define SOE_MAXNUM 50 //最大条数
#define SOERECORD_LENGTH 10 //一条记录长度
typedef struct
{
    Uint8 Number; //点号
    Uint8 State; //状态
    
    Uint8 Year; //时间
    Uint8 Month;
    Uint8 Day;
    Uint8 Hour;
    Uint8 Minute;
    Uint8 Second;
    Uint16 Msecond;
}SOERecordStruct;


//遥信变位SOE结构体
#define  MaxSOEBuf	  	 100  	//最大SOE的EEP缓存容量
typedef struct RegSOEStruct
{
	SOERecordStruct Buf[MaxSOEBuf]; //记录BUF
	Uint8    	PWrite;			    //SOE缓冲区写指针	
	Uint8   	PReadEEP;		    //EEP存储用
    Uint8       PReadLora;          //LORA读指针
}RegSOEStructType;


//整点冻结结构体
#define HOURFREEZE_MAXNUM 50 //最大条数
#define HOURFREEZE_LENGTH  40 //一条记录长度
typedef struct
{
    Uint8 Year; //时间
    Uint8 Month;
    Uint8 Day;
    Uint8 Hour;
    Uint8 Minute;
    Uint8 Second;
    Uint16 Msecond;
    
    Uint32 ZX_PEnergySum; //总正向有功电能
    Uint32 ZX_PEnergyA; //A相正向有功电能
    Uint32 ZX_PEnergyB; //B相正向有功电能
    Uint32 ZX_PEnergyC; //C相正向有功电能
    
    Uint32 FX_PEnergySum; //总反向有功电能
    Uint32 FX_PEnergyA; //A相反向有功电能
    Uint32 FX_PEnergyB; //B相反向有功电能
    Uint32 FX_PEnergyC; //C相反向有功电能
}HourFreezeStruct;


//遥控记录结构体
#define YKRECORD_MAXNUM 20 //最大条数
#define YKRECORD_LENGTH 12 //一条记录长度
typedef struct
{
    Uint8 Year; //时间
    Uint8 Month;
    Uint8 Day;
    Uint8 Hour;
    Uint8 Minute;
    Uint8 Second;
    Uint16 Msecond;
    Uint16 YKCmd;//遥控命令
    Uint16 YKCmdData; //遥控内容
}YKRecordStruct;

//遥控命令BUF结构体
#define YKCMDBUF_MAXNUM 10 // 遥控命令BUF最大个数
typedef struct
{
    YKRecordStruct YKRecordBuf[YKCMDBUF_MAXNUM];
    Uint8 CmdFlag;  //命令标志, TRUE-有命令， FALSE-没有命令
    Uint8 PWrite;
    Uint8 PRead;
}YKCmdRecordBufStruct;


//事件记录结构体
#define EVENTRECORD_MAXNUM 20 //最大条数
#define EVENTRECORD_LENGTH 22 //一条记录长度
typedef struct
{
    Uint8 Year; //时间
    Uint8 Month;
    Uint8 Day;
    Uint8 Hour;
    Uint8 Minute;
    Uint8 Second;
    Uint16 Msecond;
    
    Uint16 ProtectType; //保护类型，指遥信点号
    Uint16 Ua;
    Uint16 Ub;
    Uint16 Uc;
    Uint16 Ia;
    Uint16 Ib;
    Uint16 Ic;
}EventRecordStruct;

#define EVENTRECORDBUFNUM 10  //记录BUF中最大存储的记录条数
typedef struct
{
    EventRecordStruct Buf[EVENTRECORDBUFNUM];
    Uint8 PWrite;
    Uint8 PReadEEP;
}EventRecordBufStruct;




//************************************************************//
//记录存储结构
//************************************************************//
//SOE存储结构
#define EEP_SOERecordIndex EEP_SOERecord  //索引
#define EEP_SOERecordData (EEP_SOERecordIndex + HISTORYINDEX_LENGTH) //记录起始地址

//YK记录存储结构
#define EEP_YKRecordIndex EEP_YKRecord
#define EEP_YKRecordData (EEP_YKRecordIndex + HISTORYINDEX_LENGTH)

//事件记录存储结构
#define EEP_EventRecordIndex EEP_EventRecord
#define EEP_EventRecordData (EEP_EventRecordIndex + HISTORYINDEX_LENGTH)

//小时冻结存储结构
#define EEP_HourFreezeIndex EEP_HourFreeze
#define EEP_HourFreezeData (EEP_HourFreezeIndex + HISTORYINDEX_LENGTH)



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void HistoryEnergyDataProc(void);
extern void ClearHourFreezeData(void);
extern Uint16 GetHourFreezeNumber(void);
extern void GetHourFreeze(Uint16 num, HourFreezeStruct *buf);

extern void SaveSOERecord(RegSOEStructType *buf);
extern void ClearSOERecord(void);
extern Uint16 GetSOERecordNumber(void);
extern void GetSOERecord(Uint16 num, SOERecordStruct *buf);
    
extern void SaveYKRecord(YKCmdRecordBufStruct *buf);
extern void ClearYKRecord(void);
extern Uint16 GetYKRecordNumber(void);
extern void GetYKRecord(Uint16 num, YKRecordStruct *buf);

extern void SaveEventRecord(EventRecordBufStruct *buf);
extern void ClearEventRecord(void);
extern Uint16 GetEventRecordNumber(void);
extern void GetEventRecord(Uint16 num, EventRecordStruct *buf);



#endif

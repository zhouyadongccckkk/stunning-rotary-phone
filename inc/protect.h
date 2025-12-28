#ifndef _PROTECT_H
#define _PROTECT_H


#include "datatype.h"



#define PROTECTDELAY_RATIO 1000  //保护延时由参数转成定值延时的系数


//保护判定结果
enum ProtectResult
{
    BH_NO = 0, //保护判别后，不满足条件，返回0
    BH_YES = 1, //保护判别后，满足条件，返回1
};


//保护动作类型
enum ProtectType
{
    PROTECT_CHECK = 1,  //检测
    PROTECT_CHECH_EXPORT1 = 2, //检测并出口1
    
};


//保护参数结构体
struct CommonFixStruct
{
    Uint8 Enable;  //功能配置
    Uint16 FixValue; //定值
    Uint32 Delay; //延时,单位ms
};

typedef struct
{
    struct CommonFixStruct OverVoltage; //过压
    struct CommonFixStruct LowVoltage; //低压
    struct CommonFixStruct BreakPhase; //断相
    
}AllProtectFixStruct;


//保护计时结构体
typedef struct
{
    Uint32 OverVoltage; //过压
    Uint32 LowVoltage; //低压
    Uint32 BreakPhase; //断相

}ProtectCountStruct;



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void ProtectAllProcess(void);
extern void ProtectDataInit(void);






#endif

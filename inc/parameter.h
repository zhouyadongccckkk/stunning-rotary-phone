#ifndef _PARAMETER_H
#define _PARAMETER_H


#include "datatype.h"

#define SOFTVERLEN 16 //版本信息


#define EEP_InitCoeffFlag 0xAA56 //EEP系数初始化标志
#define EEP_InitParaFlag 0xAA55  //EEP参数初始化标志

//保护参数
typedef struct
{  
    Uint16 OverVoltage_Switch; //过压
    Uint16 OverVoltage_Value;
    Uint16 OverVoltage_Delay;
    
    Uint16 LowVoltage_Switch; //低压
    Uint16 LowVoltage_Value;
    Uint16 LowVoltage_Delay;
    
    Uint16 BreakPhase_Switch; //断相
    Uint16 BreakPhase_Value;
    Uint16 BreakPhase_Delay;

    Uint16 DataCRC; //CRC  
}EEP_ProtectParaStruct;

//通用参数
typedef struct
{  
    Uint16 LoraAddr; //LORA地址
    Uint16 LoraChannel; //LORA通道
    Uint16 LoraDstAddr; //LORA目的地址
    Uint16 LoraDstChannel; //LORA目的通道
    
    Uint16 DeviceAddr; //设备地址    
    Uint16 CTPrimary; //CT一次值
    Uint16 CTSecond; //CT二次值
    Uint16 DOPulseWidth; //出口脉冲宽度
    
    Uint16 DI1InitState; //DI1
    Uint16 DI1Config;
    Uint16 DI2InitState; //DI2
    Uint16 DI2Config;  

    Uint16 DataCRC; //CRC
}EEP_CommonParaStruct;

//通道系数
typedef struct
{  
    Uint16 CoeffUa; //通道系数
    Uint16 CoeffUb;
    Uint16 CoeffUc;    
    Uint16 CoeffIa;
    Uint16 CoeffIb;
    Uint16 CoeffIc;
    Uint16 UMaxValue; //最大值
    Uint16 IMaxValue;
    
    Uint16 DataCRC; //CRC
}EEP_CoeffParaStruct;

//所有参数
typedef struct
{
    EEP_CommonParaStruct CommonPara; //通用参数
    EEP_ProtectParaStruct ProtectPara; //保护参数   
    EEP_CoeffParaStruct CoeffPara; //通道系数
}AllParamterStruct;

//参数改变标志
typedef struct
{
    Uint32 LoraPara:1;      //LORA参数
    Uint32 ProtectPara:1;   //保护参数
    Uint32 CoeffPara:1; //通道系数    
    Uint32 DIPara:1;  //DI参数
    
    Uint32 Reserve:28;
    
}ParaChangeFlagStruct;

//参数范围结构体
typedef struct
{
    Uint16 Min; //最小值
    Uint16 Max; //最大值
}ParaRangeStruct;


//float类型保护参数结构体
typedef struct
{
    float OverVoltage_Switch;
    float OverVoltage_Value;
    float OverVoltage_Delay;
    
    float LowVoltage_Switch;
    float LowVoltage_Value;
    float LowVoltage_Delay;
    
    float BreakPhase_Switch;
    float BreakPhase_Value;
    float BreakPhase_Delay;   
}ProtectFloatParaStruct;

//float类型通道系数
typedef struct
{
    float CoeffUa;
    float CoeffUb;
    float CoeffUc;    
    float CoeffIa;
    float CoeffIb;
    float CoeffIc;
    float UMaxValue;
    float IMaxValue;
}CoeffFloatParaStruct;



//************************************************************//
//EEPROM地址分配
//************************************************************//
//通道系数
#define EEP_WriteCoeffFlag 0 //两个字节标志
#define EEP_YCChannelCoeff 2


//写参数标志
#define EEP_WriteParaFlag 100 //两个字节标志
//普通参数
#define EEP_CommonPara 102
//保护参数
#define EEP_ProtectPara 250
//厂内参数
#define EEP_FactoryPara 350



//电量
#define EEP_EnergyData 400
//SOE记录
#define EEP_SOERecord 600
//YK记录
#define EEP_YKRecord 2000
//事件记录
#define EEP_EventRecord 2500
//小时冻结
#define EEP_HourFreeze 3500





//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Para_ParaDeinit(void);
extern void Para_CoeffDeinit(void);
extern void Para_PowerOnInit(void);
extern void Para_SaveCommonPara(void);
extern void Para_SaveProtectPara(void);
extern void Para_SaveCoeffPara(void);
extern void Para_GetFloatProtectPara(ProtectFloatParaStruct *floatpara);
extern void Para_GetFloatCoeff(CoeffFloatParaStruct *floatpara);

#endif

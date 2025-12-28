#include "parameter.h"
#include "at24cxx.h"
#include "publiclib.h"


//************************************************************//
//软件版本号
//************************************************************//
Uint8 g_SoftVersion[SOFTVERLEN] = {1, 1}; //第一个字节是大版本，第二个字节是小版本


//************************************************************//
//全局变量定义
//************************************************************//
AllParamterStruct g_AllParameter; //所有参数
ParaChangeFlagStruct g_ParaChangeFlag; //参数改变标志
 


//参数的范围定义
const ParaRangeStruct ParaRangeList[] = {
{0x0000,  0xFFFE},  //0x0010,LORA模块地址
{0x0000,  0x00C8},  //0x0011,LOAR模块信道
{0x0000,  0xFFFE},  //0x0012,LORA目标地址
{0x0000,  0x00C8},  //0x0013,LOAR目标信道

{0x0000,  0x0000},  //0x0014
{0x0000,  0x0000},  //0x0015

{0x0000,  0x00FE},  //0x0016,设备地址
{0x0000,  0xFFFF},  //0x0017,CT变比

{0x0000,  0xFFFF},  //0x0018,出口脉冲宽度
{0x0000,  0xFFFF},  //0x0019,CT二次值
{0x0000,  0x0000},  //0x001A
{0x0000,  0x0000},  //0x001B
{0x0000,  0x0000},  //0x001C
{0x0000,  0x0000},  //0x001D
{0x0000,  0x0000},  //0x001E
{0x0000,  0x0000},  //0x001F

{0x0000,  0x0001},  //0x0020,DI1初始状态
{0x0000,  0x0001},  //0x0021,DI1配置
{0x0000,  0x0001},  //0x0022,DI2初始状态
{0x0000,  0x0001},  //0x0023,DI2配置

{0x0000,  0x0000},  //0x0024
{0x0000,  0x0000},  //0x0025
{0x0000,  0x0000},  //0x0026
{0x0000,  0x0000},  //0x0027
{0x0000,  0x0000},  //0x0028
{0x0000,  0x0000},  //0x0029
{0x0000,  0x0000},  //0x002A
{0x0000,  0x0000},  //0x002B
{0x0000,  0x0000},  //0x002C
{0x0000,  0x0000},  //0x002D
{0x0000,  0x0000},  //0x002E
{0x0000,  0x0000},  //0x002F

{0x0000,  0x0002},  //0x0030,过压保护投退  
{0,       3800, },  //0x0031,过压保护定值
{0,       60000 },  //0x0032,过压保护延时

{0x0000,  0x0002},  //0x0033,低压保护投退  
{0,       3800, },  //0x0034,低压保护定值
{0,       60000 },  //0x0035,低压保护延时

{0x0000,  0x0002},  //0x0036,断相保护投退  
{0,       3800  },  //0x0037,断相保护定值
{0,       60000 },  //0x0038,断相保护延时

};


//厂内参数
const ParaRangeStruct FactoryParaRangeList[] = {
{0,      0xFFFF},  //0x0200,电压满度值
{0,      0xFFFF},  //0x0201,电流满度值

{0x0000,  0x0000},  //0x0202
{0x0000,  0x0000},  //0x0203
{0x0000,  0x0000},  //0x0204
{0x0000,  0x0000},  //0x0205
{0x0000,  0x0000},  //0x0206
{0x0000,  0x0000},  //0x0207

{0,      0xFFFF},  //0x0208,Ua通道系数
{0,      0xFFFF},  //0x0209,Ub通道系数
{0,      0xFFFF},  //0x020A,Uc通道系数
{0,      0xFFFF},  //0x020B,Ia通道系数
{0,      0xFFFF},  //0x020C,Ib通道系数
{0,      0xFFFF},  //0x020D,Ic通道系数

};



/**********************************************************************
//函数名称： Para_SaveCommonPara
//函数功能： 保存通用参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_SaveCommonPara(void)
{
    g_AllParameter.CommonPara.DataCRC = CalCDataCRC16((Uint8 *)&g_AllParameter.CommonPara, sizeof(EEP_CommonParaStruct) - 2);
    Eeprom_WriteData(EEP_CommonPara, (Uint8 *)&g_AllParameter.CommonPara, sizeof(EEP_CommonParaStruct));
}


/**********************************************************************
//函数名称： Para_ReadCommonPara
//函数功能： 读取通用参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_ReadCommonPara(void)
{
    Uint16 tempcrc = 0;
    
    for(Uint8 n = 0; n < 3; n++)
    {
        Eeprom_ReadData(EEP_CommonPara, (Uint8 *)&g_AllParameter.CommonPara, sizeof(EEP_CommonParaStruct));
        tempcrc = CalCDataCRC16((Uint8 *)&g_AllParameter.CommonPara, sizeof(EEP_CommonParaStruct) - 2);
        if(tempcrc == g_AllParameter.CommonPara.DataCRC)
        {
            break;
        }
    } 
}


/**********************************************************************
//函数名称： Para_SaveProtectPara
//函数功能： 保存保护参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_SaveProtectPara(void)
{
    g_AllParameter.ProtectPara.DataCRC = CalCDataCRC16((Uint8 *)&g_AllParameter.ProtectPara, sizeof(EEP_ProtectParaStruct) - 2);
    Eeprom_WriteData(EEP_ProtectPara, (Uint8 *)&g_AllParameter.ProtectPara, sizeof(EEP_ProtectParaStruct));
}


/**********************************************************************
//函数名称： Para_ReadProtectPara
//函数功能： 读取保护参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_ReadProtectPara(void)
{
    Uint16 tempcrc = 0;
    
    for(Uint8 n = 0; n < 3; n++)
    {
        Eeprom_ReadData(EEP_ProtectPara, (Uint8 *)&g_AllParameter.ProtectPara, sizeof(EEP_ProtectParaStruct));
        tempcrc = CalCDataCRC16((Uint8 *)&g_AllParameter.ProtectPara, sizeof(EEP_ProtectParaStruct) - 2);
        if(tempcrc == g_AllParameter.ProtectPara.DataCRC)
        {
            break;
        }
    }  
}


/**********************************************************************
//函数名称： Para_SaveCoeffPara
//函数功能： 保存通道系数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_SaveCoeffPara(void)
{
    g_AllParameter.CoeffPara.DataCRC = CalCDataCRC16((Uint8 *)&g_AllParameter.CoeffPara, sizeof(EEP_CoeffParaStruct) - 2);
    Eeprom_WriteData(EEP_YCChannelCoeff, (Uint8 *)&g_AllParameter.CoeffPara, sizeof(EEP_CoeffParaStruct));
}


/**********************************************************************
//函数名称： Para_ReadCoeffPara
//函数功能： 读取通道系数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_ReadCoeffPara(void)
{
    Uint16 tempcrc = 0;
    
    for(Uint8 n = 0; n < 3; n++)
    {
        Eeprom_ReadData(EEP_YCChannelCoeff, (Uint8 *)&g_AllParameter.CoeffPara, sizeof(EEP_CoeffParaStruct));
        tempcrc = CalCDataCRC16((Uint8 *)&g_AllParameter.CoeffPara, sizeof(EEP_CoeffParaStruct) - 2);
        if(tempcrc == g_AllParameter.CoeffPara.DataCRC)
        {
            break;
        }
    }  
}



/**********************************************************************
//函数名称： Para_ParaDeinit
//函数功能： 参数初始化成默认值
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_ParaDeinit(void)
{
    g_AllParameter.CommonPara.LoraAddr = 0;
    g_AllParameter.CommonPara.LoraChannel = 0x2E;
    g_AllParameter.CommonPara.LoraDstAddr = 0;
    g_AllParameter.CommonPara.LoraDstChannel = 0x2E;
    
    g_AllParameter.CommonPara.DeviceAddr = 1;
    g_AllParameter.CommonPara.CTPrimary = 20;
    g_AllParameter.CommonPara.DOPulseWidth = 100;
    g_AllParameter.CommonPara.CTSecond = 20;
    
    g_AllParameter.CommonPara.DI1InitState = 0;
    g_AllParameter.CommonPara.DI1Config = 0;
    g_AllParameter.CommonPara.DI2InitState = 0;
    g_AllParameter.CommonPara.DI2Config = 0;
    
    g_AllParameter.ProtectPara.OverVoltage_Switch = 0;
    g_AllParameter.ProtectPara.OverVoltage_Value = 3800;
    g_AllParameter.ProtectPara.OverVoltage_Delay = 60000;
    
    g_AllParameter.ProtectPara.LowVoltage_Switch = 0;
    g_AllParameter.ProtectPara.LowVoltage_Value = 3800;
    g_AllParameter.ProtectPara.LowVoltage_Delay = 60000;
    
    g_AllParameter.ProtectPara.BreakPhase_Switch = 0;
    g_AllParameter.ProtectPara.BreakPhase_Value = 3800;
    g_AllParameter.ProtectPara.BreakPhase_Delay = 60000;
    
    //存储EEP
    Para_SaveCommonPara();
    Para_SaveProtectPara();        
}


/**********************************************************************
//函数名称： Para_CoeffDeinit
//函数功能： 初始化成默认值
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_CoeffDeinit(void)
{
    g_AllParameter.CoeffPara.CoeffUa = 14100;
    g_AllParameter.CoeffPara.CoeffUb = 14100;
    g_AllParameter.CoeffPara.CoeffUc = 14100;
    g_AllParameter.CoeffPara.CoeffIa = 14100;
    g_AllParameter.CoeffPara.CoeffIb = 14100;
    g_AllParameter.CoeffPara.CoeffIc = 14100;
    
    g_AllParameter.CoeffPara.UMaxValue = 300;
    g_AllParameter.CoeffPara.IMaxValue = 20;
    
    //存储EEP
    Para_SaveCoeffPara();        
}



/**********************************************************************
//函数名称： Para_EEPInitFlagProc
//函数功能： 初始化标志处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_EEPInitFlagProc(void)
{
    Uint16 flag = 0;
    Uint16 flaglen = 2; //标志是2字节
    
    Eeprom_ReadData(EEP_WriteCoeffFlag, (Uint8 *)&flag, flaglen);
    if(flag != EEP_InitCoeffFlag)
    {
        Para_CoeffDeinit();
        
        //写入标志
        flag = EEP_InitCoeffFlag;
        Eeprom_WriteData(EEP_WriteCoeffFlag, (Uint8 *)&flag, flaglen);
    }
    
    Eeprom_ReadData(EEP_WriteParaFlag, (Uint8 *)&flag, flaglen);
    if(flag != EEP_InitParaFlag)
    {
        Para_ParaDeinit();
        
        //写入标志
        flag = EEP_InitParaFlag;
        Eeprom_WriteData(EEP_WriteParaFlag, (Uint8 *)&flag, flaglen);
    }
}



/**********************************************************************
//函数名称： Para_PowerOnInit
//函数功能： 参数上电初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_PowerOnInit(void)
{
    Para_EEPInitFlagProc();    
    Para_ReadCommonPara();
    Para_ReadProtectPara();
    Para_ReadCoeffPara();
}



/**********************************************************************
//函数名称： Para_GetFloatProtectPara
//函数功能： 获取复电保护参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_GetFloatProtectPara(ProtectFloatParaStruct *floatpara)
{
    floatpara->OverVoltage_Switch = g_AllParameter.ProtectPara.OverVoltage_Switch;
    floatpara->OverVoltage_Value = (float)g_AllParameter.ProtectPara.OverVoltage_Value * 0.1;
    floatpara->OverVoltage_Delay = (float)g_AllParameter.ProtectPara.OverVoltage_Delay * 0.01;
    
    floatpara->LowVoltage_Switch = g_AllParameter.ProtectPara.LowVoltage_Switch;
    floatpara->LowVoltage_Value = (float)g_AllParameter.ProtectPara.LowVoltage_Value * 0.1;
    floatpara->LowVoltage_Delay = (float)g_AllParameter.ProtectPara.LowVoltage_Delay * 0.01;
    
    floatpara->BreakPhase_Switch = g_AllParameter.ProtectPara.BreakPhase_Switch;
    floatpara->BreakPhase_Value = (float)g_AllParameter.ProtectPara.BreakPhase_Value * 0.1;
    floatpara->BreakPhase_Delay = (float)g_AllParameter.ProtectPara.BreakPhase_Delay * 0.01;
    
}


/**********************************************************************
//函数名称： Para_GetFloatCoeff
//函数功能： 获取浮点系数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Para_GetFloatCoeff(CoeffFloatParaStruct *floatpara)
{
    floatpara->UMaxValue = g_AllParameter.CoeffPara.UMaxValue;
    floatpara->IMaxValue = (float)g_AllParameter.CoeffPara.IMaxValue * 0.001;
    floatpara->CoeffUa = (float)g_AllParameter.CoeffPara.CoeffUa * 0.0001;
    floatpara->CoeffUb = (float)g_AllParameter.CoeffPara.CoeffUb * 0.0001;
    floatpara->CoeffUc = (float)g_AllParameter.CoeffPara.CoeffUc * 0.0001;
    floatpara->CoeffIa = (float)g_AllParameter.CoeffPara.CoeffIa * 0.0001;
    floatpara->CoeffIb = (float)g_AllParameter.CoeffPara.CoeffIb * 0.0001;
    floatpara->CoeffIc = (float)g_AllParameter.CoeffPara.CoeffIc * 0.0001;
}





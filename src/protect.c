#include "protect.h"
#include "instantaneous.h"
#include "yxhandle.h"
#include "ykhandle.h"
#include "parameter.h"


//************************************************************//
//外部全局变量
//************************************************************//
extern AllYXUnion g_RunYX;
extern IntRealAnalogYcStructType   IntRealAnalogVal;   		//来自模拟采样的定点实时YC值
extern KForFixValChangeStructType  K_ForFixValChange;		//将设定定值转换为码值所需的系数

extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志



//************************************************************//
//全局变量定义
//************************************************************//
AllProtectFixStruct g_AllProtectFix;
ProtectCountStruct g_ProtectCount;




/**********************************************************************
//函数名称： ProtectFixInit
//函数功能： 定值初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ProtectFixInit(void)
{
    ProtectFloatParaStruct para;
    Para_GetFloatProtectPara(&para);
    
    g_AllProtectFix.OverVoltage.Enable = para.OverVoltage_Switch;
    g_AllProtectFix.OverVoltage.FixValue = para.OverVoltage_Value * K_ForFixValChange.Ux_Coefficient;
    g_AllProtectFix.OverVoltage.Delay = para.OverVoltage_Delay * PROTECTDELAY_RATIO;
    
    g_AllProtectFix.LowVoltage.Enable = para.LowVoltage_Switch;
    g_AllProtectFix.LowVoltage.FixValue = para.LowVoltage_Value * K_ForFixValChange.Ux_Coefficient;
    g_AllProtectFix.LowVoltage.Delay = para.LowVoltage_Delay * PROTECTDELAY_RATIO;
    
    g_AllProtectFix.BreakPhase.Enable = para.BreakPhase_Switch;
    g_AllProtectFix.BreakPhase.FixValue = para.BreakPhase_Value * K_ForFixValChange.Ux_Coefficient;
    g_AllProtectFix.BreakPhase.Delay = para.BreakPhase_Delay * PROTECTDELAY_RATIO;
    

}

/**********************************************************************
//函数名称： ProtectDataInit
//函数功能： 保护数据初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ProtectDataInit(void)
{
    ProtectFixInit();
    memset(&g_ProtectCount, 0, sizeof(ProtectCountStruct));
}


/**********************************************************************
//函数名称： ProtectActionProcess
//函数功能： 保护动作处理
//输入参数： protecttype: 见保护类型ProtectType
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ProtectActionProcess(Uint8 protecttype)
{
    switch(protecttype)
    {
        case PROTECT_CHECH_EXPORT1:
        {
            ReceiveExportCTL(EXPORTtNUM_1, EXPROTCMD_TRIP);   
            break;
        }
        default:
            break;
    }
}



/**********************************************************************
//函数名称： OverVoltageProtectProc
//函数功能： 过压保护
//输入参数： 
//输出参数： 
//返回值：见保护结果ProtectResult
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 OverVoltageProtectProc(void)
{
    Uint8 result = BH_NO;
    
    if((g_AllProtectFix.OverVoltage.Enable != 0) && (IntRealAnalogVal.ULMax > g_AllProtectFix.OverVoltage.FixValue))
    {        
        g_ProtectCount.OverVoltage++;
        if(g_ProtectCount.OverVoltage > g_AllProtectFix.OverVoltage.Delay)
        {
            g_ProtectCount.OverVoltage = g_AllProtectFix.OverVoltage.Delay + 1;                                    
            result = BH_YES;
        }        
    }
    else //计时清零
    {
        g_ProtectCount.OverVoltage = 0;
    }
    
    return result;
}


/**********************************************************************
//函数名称： LowVoltageProtectProc
//函数功能： 低压保护
//输入参数： 
//输出参数： 
//返回值：见保护结果ProtectResult
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 LowVoltageProtectProc(void)
{
    Uint8 result = BH_NO;
  
    if((g_AllProtectFix.LowVoltage.Enable != 0) 
        && (IntRealAnalogVal.ULMin < g_AllProtectFix.LowVoltage.FixValue)
        && (IntRealAnalogVal.ULMax > 36 * K_ForFixValChange.Ux_Coefficient))
    {        
        g_ProtectCount.LowVoltage++;
        if(g_ProtectCount.LowVoltage > g_AllProtectFix.LowVoltage.Delay)
        {
            g_ProtectCount.LowVoltage = g_AllProtectFix.LowVoltage.Delay + 1;                                  
            result = BH_YES;
        }        
    }
    else   //计时清零
    {
        g_ProtectCount.LowVoltage = 0;
    }

    return result;
}


/**********************************************************************
//函数名称： BreakPhaseConditionCheck
//函数功能： 断相保护条件判断
//输入参数： 
//输出参数： 
//返回值：0-不满足   1-满足
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 BreakPhaseConditionCheck(void)
{
    Uint8 ret = 0;
    
    if((g_AllProtectFix.BreakPhase.Enable != 0)
        && (IntRealAnalogVal.ULMax < (36 * K_ForFixValChange.Ux_Coefficient))
        && (IntRealAnalogVal.IpMax > (0.2 * K_ForFixValChange.Ix_Coefficient)))
    {
        ret = 1;
    }
    else if((g_AllProtectFix.BreakPhase.Enable != 0)
            && (IntRealAnalogVal.ULMax > g_AllProtectFix.BreakPhase.FixValue)
            && (IntRealAnalogVal.ULMin < g_AllProtectFix.BreakPhase.FixValue))
    {
        ret = 1;
    }
    
    return ret;
}


/**********************************************************************
//函数名称： BreakPhaseProtectProc
//函数功能： 断相保护
//输入参数： 
//输出参数： 
//返回值：见保护结果ProtectResult
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 BreakPhaseProtectProc(void)
{
    Uint8 result = BH_NO;
    
    if(BreakPhaseConditionCheck() == 1)
    {
        g_ProtectCount.BreakPhase++;
        if(g_ProtectCount.BreakPhase > g_AllProtectFix.BreakPhase.Delay)
        {
            g_ProtectCount.BreakPhase = g_AllProtectFix.BreakPhase.Delay + 1;
            result = BH_YES;
        }
    }     
    else
    {
        g_ProtectCount.BreakPhase = 0;
    }
  
    return result;
}



/**********************************************************************
//函数名称： ProtectAllProcess
//函数功能： 所有保护处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ProtectAllProcess(void)
{
    Uint8 result = 0;
    
    //定值处理
    if(g_ParaChangeFlag.ProtectPara == 1)
    {
        ProtectDataInit();
        g_ParaChangeFlag.ProtectPara = 0;
    }
    
    //过压保护
    result = OverVoltageProtectProc();
    if(result == BH_YES)
    {
        g_RunYX.Group.BhYX.Bit.OverVoltage = 1;
        //动作处理
        ProtectActionProcess(g_AllProtectFix.OverVoltage.Enable);
    }
    else if(result == BH_NO)
    {
        g_RunYX.Group.BhYX.Bit.OverVoltage = 0;
    }
    
    //低压保护
    result = LowVoltageProtectProc();
    if(result == BH_YES)
    {
        g_RunYX.Group.BhYX.Bit.LowVoltage = 1;
        //动作处理
        ProtectActionProcess(g_AllProtectFix.LowVoltage.Enable);
    }
    else if(result == BH_NO)
    {
        g_RunYX.Group.BhYX.Bit.LowVoltage = 0;
    }
    
    //断相保护
    result = BreakPhaseProtectProc();
    if(result == BH_YES)
    {
        g_RunYX.Group.BhYX.Bit.BreakPhase = 1;
        //动作处理
        ProtectActionProcess(g_AllProtectFix.BreakPhase.Enable);
    }
    else if(result == BH_NO)
    {
        g_RunYX.Group.BhYX.Bit.BreakPhase = 0;
    }
}






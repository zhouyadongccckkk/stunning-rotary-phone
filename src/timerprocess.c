#include "timerprocess.h"
#include "yxhandle.h"
#include "ykhandle.h"
#include "energy.h"
#include "protect.h"
#include "lora.h"
#include "rs485.h"
#include "led.h"
#include "energy.h"
#include "lora.h"



//************************************************************//
//外部全局变量
//************************************************************//
extern LedTimeCountStruct g_LedTime;
extern LoraInitStruct g_LoraInit;
extern LoraTimeCountStruct g_LoraTime;

extern RS485TimeCountStruct g_RS485TimeCount;

extern EnergyTimeCountStruct g_EnergyTime;



//************************************************************//
//全局变量定义
//************************************************************//
TimerCountStruct g_TimerTick;




/**********************************************************************
//函数名称： Timer_1ms_Handle
//函数功能： 1毫秒中断处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Timer_1ms_Handle(void)
{
    //毫秒时间处理
    if(++g_TimerTick.XmsTick >= 1000)
    {
        g_TimerTick.XmsTick = 0;
        g_TimerTick.XsTick++;
        
        //累计1s，秒时间处理
        g_EnergyTime.EnergySaveDelay_sec++;
    }    
    g_RS485TimeCount.RS485_RxWaitDelay_ms++;
    g_LoraTime.RxWaitDelay_ms++;
    
    g_EnergyTime.CalcEnergyDelay_ms++;
    if(g_EnergyTime.CalcEnergyDelay_ms >= ENERGY_INTERVAL) //电量累加处理
    {
        g_EnergyTime.CalcEnergyDelay_ms = 0;
        CalculateEnergyProcess();
    }
    
    
    g_LedTime.RunLedDelay_ms++;
    g_LedTime.LoraTxLedDelay_ms++;
    
    LoraFreeStateCountTimeProc();//LORA空闲状态处理    
    g_LoraInit.Msecond++;
    
    ProtectAllProcess();//保护处理
    AllYxTotalHandle(); //遥信处理
    ExportTotalHandle(); //出口处理
}


/**********************************************************************
//函数名称： Timer_1ms_Handle
//函数功能： 1秒任务处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Timer_Second_Handle(void)
{

}

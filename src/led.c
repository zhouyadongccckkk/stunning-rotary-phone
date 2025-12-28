#include "led.h"
#include "timerprocess.h"
#include "bsp.h"


//************************************************************//
//全局变量定义
//************************************************************//
LedTimeCountStruct g_LedTime; //时间计时
LedRunStateStruct g_LedRunState; //运行状态



/**********************************************************************
//函数名称： LedProcess
//函数功能： LED任务处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LedProcess(void)
{
    //运行灯闪烁
    if(g_LedTime.RunLedDelay_ms >= RUNLEDDELAY)
    {
        g_LedTime.RunLedDelay_ms = 0;    
        ControlLed(LED_RUN, LEDCMD_REVERSE); 
    }
    
    //LORA通道灯
    if(g_LedRunState.LoraRunFlag == LedState_RUN)
    {
        g_LedRunState.LoraRunFlag = LedState_STOP;
        g_LedTime.LoraTxLedDelay_ms = 0;
        ControlLed(LED_LORATX, LEDCMD_RUN);
    }
    else
    {
        if(g_LedTime.LoraTxLedDelay_ms >= LORATXLEDDELAY) //延时灭
        {
            ControlLed(LED_LORATX, LEDCMD_STOP);
        }
    }
}




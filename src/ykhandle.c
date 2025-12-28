#include "ykhandle.h"
#include "bsp.h"
#include "ringbuffer.h"
#include "parameter.h"
#include "yxhandle.h"
#include "rtc.h"
#include "instantaneous.h"
#include "energy.h"
#include "protect.h"
#include "autocalibrate.h"


//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数
extern AutoCalibrateStruct g_AutoCalibrate;
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志



//************************************************************//
//全局变量定义
//************************************************************//
ExportCTLStruct g_ExportCTL[EXPORTMAXNUM]; //出口BUF
YKCmdFlagStruct g_YKCmdFlag; //遥控命令标志
YKCmdRecordBufStruct g_YKCmdRecordBuf; //遥控命令BUF
ExprotStateStruct g_ExprotState[EXPORTMAXNUM]; //出口状态



/**********************************************************************
//函数名称： ExportTotalHandle
//函数功能： 出口处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Export_Init(void)
{
    memset(g_ExportCTL, 0, sizeof(ExportCTLStruct));
    
    //出口状态清零
    for(Uint8 n = 0; n < EXPORTMAXNUM; n++)
    {
        ControlExport(n, EXPORTCMD_STOP);
        g_ExprotState[n].DOStateFlag = 0; //跳闸状态清零
    }
}



/**********************************************************************
//函数名称： ReceiveExportCTL
//函数功能： 接收出口控制命令
//输入参数： exportnum:出口号, 见出口类型ExportNumber ; cmd:命令,见命令类型ExprotCmdType
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ReceiveExportCTL(Uint8 exportnum, Uint8 cmd)
{
    if(exportnum < EXPORTMAXNUM)
    {
        g_ExportCTL[exportnum].CmdFlag = TRUE;
        g_ExportCTL[exportnum].CmdBuf[g_ExportCTL[exportnum].PWrite] = cmd;
        g_ExportCTL[exportnum].PWrite = RingBufferPointAddOne(g_ExportCTL[exportnum].PWrite, EXPORTCMDBUF_MAXNUM);
    }
}



/**********************************************************************
//函数名称： ExportTotalHandle
//函数功能： 出口处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ExportTotalHandle(void) 
{
    Uint8 tripflag = 0; 
    Uint8 closeflag = 0;
    
    for(Uint8 n = 0; n < EXPORTMAXNUM; n++)
    {
        if(g_ExportCTL[n].CmdFlag == TRUE)
        {
           while(g_ExportCTL[n].PRead != g_ExportCTL[n].PWrite)  //轮询所有命令
           {
               if(g_ExportCTL[n].CmdBuf[g_ExportCTL[n].PRead] == EXPROTCMD_TRIP)
               {
                   tripflag = 1;
               }
               else if(g_ExportCTL[n].CmdBuf[g_ExportCTL[n].PRead] == EXPROTCMD_CLOSE)
               {
                   closeflag = 1;
               }
               g_ExportCTL[n].PRead = RingBufferPointAddOne(g_ExportCTL[n].PRead, EXPORTCMDBUF_MAXNUM);
           }               
           g_ExportCTL[n].CmdFlag = FALSE;
        }
        
        if(g_ExprotState[n].DOPulseFlag == 1) //如果在输出脉冲，脉冲时间处理
        {
            g_ExprotState[n].DOPulseDelayCount_ms++;
            if(g_ExprotState[n].DOPulseDelayCount_ms > g_AllParameter.CommonPara.DOPulseWidth)
            {
                g_ExprotState[n].DOPulseFlag = 0;
                ControlExport(n, EXPORTCMD_STOP);
            }
        }
        else //没有脉冲在输出
        {
            if((tripflag == 1) && (g_ExprotState[n].DOStateFlag == 0)) //如果有跳闸命令,且出口没有动作，则跳闸
            {            
                ControlExport(n, EXPORTCMD_RUN);
                g_ExprotState[n].DOStateFlag = 1;
                g_ExprotState[n].DOPulseFlag = 1;
                g_ExprotState[n].DOPulseDelayCount_ms = 0;          
            }            
            else if((tripflag == 0) //没有跳闸命令，只有合闸命令，且处于跳闸状态
                    && (closeflag == 1) 
                    && (g_ExprotState[n].DOStateFlag == 1))
            {
                g_ExprotState[n].DOStateFlag = 0; //清零跳闸状态
                //执行合闸
            }
        }
    }      
}


/**********************************************************************
//函数名称： YKCmdProc
//函数功能： 遥控命令处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void YKCmdProc(void)
{    
    //所有数据初始化
    if(g_YKCmdFlag.InitAllData == 1)
    {
        g_YKCmdFlag.InitAllData = 0;        
    
        ClearAllEnergy();
        AllYcParaPowerOnInit();
        ProtectDataInit();
//        Yx_AllDataInit();
        Export_Init();
        
        ClearHourFreezeData();
        ClearSOERecord();
        ClearYKRecord();
        ClearEventRecord();
    }
    
    //参数初始化
    if(g_YKCmdFlag.InitPara == 1)
    {
        g_YKCmdFlag.InitPara = 0;
        Para_ParaDeinit();
        
        g_ParaChangeFlag.DIPara = 1;
        g_ParaChangeFlag.LoraPara = 1;
        g_ParaChangeFlag.ProtectPara = 1;
    }
    
    //历史数据初始化
    if(g_YKCmdFlag.ClearHistoryData == 1)
    {
        g_YKCmdFlag.ClearHistoryData = 0;
        ClearHourFreezeData();
        ClearSOERecord();
        ClearYKRecord();
        ClearEventRecord();        
    }
    
    //初始化通道系数
    if(g_YKCmdFlag.ClearCoeff == 1)
    {
        g_YKCmdFlag.ClearCoeff = 0;
        Para_CoeffDeinit();
        
        g_ParaChangeFlag.CoeffPara = 1;
    }
}


/**********************************************************************
//函数名称： ReceiveYKCmd
//函数功能： 接收遥控命令
//输入参数： point:点号  data:数据
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ReceiveYKCmd(Uint16 point, Uint16 data)
{
    TimeStructType clock;
    
    clock = RTC_ReadTime();
    
    g_YKCmdRecordBuf.CmdFlag = TRUE;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].YKCmd = point;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].YKCmdData = data;
    
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Year = clock.Year;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Month = clock.Month;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Day = clock.Day;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Hour = clock.Hour;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Minute = clock.Minute;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Second = clock.Second;
    g_YKCmdRecordBuf.YKRecordBuf[g_YKCmdRecordBuf.PWrite].Msecond = clock.Msecond;
    
    g_YKCmdRecordBuf.PWrite = RingBufferPointAddOne(g_YKCmdRecordBuf.PWrite, YKCMDBUF_MAXNUM);
}


/**********************************************************************
//函数名称： YkRecordProc
//函数功能： 遥控记录处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void YkRecordProc(void)
{
    SaveYKRecord(&g_YKCmdRecordBuf);
}



#include "yxhandle.h"
#include "bsp.h"
#include "rtc.h"
#include "parameter.h"
#include "ykhandle.h"
#include "instantaneous.h"
#include "ringbuffer.h"



//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志



//************************************************************//
//全局变量定义
//************************************************************//
OutYxInitStateUnion g_OutYxInitState; //外部遥信初始状态
OutYxConfigStruct g_OutYxConfig; //外部遥信配置

AllYXUnion g_RunYX, g_FinalYX, g_FinalYXOld; //遥信
OutYXScanStructType g_OutYXScan; //外部遥信扫描BUF
RegSOEStructType g_RegSOE; //遥信SOE缓冲区BUF
EventRecordBufStruct g_EventBuf; //事件记录BUF



/**********************************************************************
//函数名称： YxParaInit
//函数功能： 遥信参数初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Yx_ParaInit(void)
{
    g_OutYxInitState.All = 0;
    g_OutYxInitState.Bit.Yx1 = g_AllParameter.CommonPara.DI1InitState;
    g_OutYxInitState.Bit.Yx2 = g_AllParameter.CommonPara.DI2InitState;
    
    g_OutYxConfig.Yx1 = g_AllParameter.CommonPara.DI1Config;
    g_OutYxConfig.Yx2 = g_AllParameter.CommonPara.DI2Config;
}


/**********************************************************************
//函数名称： Yx_OutYxDataInit
//函数功能： 外部遥信数据初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Yx_OutYxDataInit(void)
{
    memset(&g_OutYXScan, 0, sizeof(OutYXScanStructType));
    
    g_RunYX.Group.OutYX.All = 0;
    g_FinalYX.Group.OutYX.All = 0;
    g_FinalYXOld.Group.OutYX.All = 0;
}


/**********************************************************************
//函数名称： Yx_AllDataInit
//函数功能： 所有数据初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Yx_AllDataInit(void)
{
    Yx_OutYxDataInit();
    memset(&g_RunYX, 0, sizeof(AllYXUnion));
    memset(&g_FinalYX, 0, sizeof(AllYXUnion));
    memset(&g_FinalYXOld, 0, sizeof(AllYXUnion));
    
    //记录缓冲区
    g_RegSOE.PReadEEP = g_RegSOE.PWrite;
    g_RegSOE.PReadLora = g_RegSOE.PWrite;

    g_EventBuf.PReadEEP = g_EventBuf.PWrite;
}


/**********************************************************************
//函数名称： Yx_PowerOnInit
//函数功能： 遥信数据上电初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Yx_PowerOnInit(void)
{
    //参数
    Yx_ParaInit();
    
    //全局变量
    Yx_AllDataInit();   
}



/**********************************************************************
//函数名称： OutYxScanHandle
//函数功能： 外部遥信扫描
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void OutYxScanHandle(void)
{
    Uint32 temp_All = 0;
    Uint8   i;
    
    temp_All = ReadOutYxInputState();
    
    //状态处理
    temp_All ^= g_OutYxInitState.All;
    
    for(i=0;i<2;i++) //外部遥信
	{
		if( (temp_All & (1<<i)) != (g_RunYX.Group.OutYX.All & (1<<i)) )			//如果和上次遥信不一样，置临时变位标志，开始计时
		{
			if(g_OutYXScan.OutYxFlag & (1<<i))								//外部遥信变位标志已经置位
			{
				//消抖
				g_OutYXScan.XdCount[i]++;	
				if(g_OutYXScan.XdCount[i] >= OUTYX_CHECKDELAY)			//大于消抖时间,放在AD中断中处理，
				{
					g_OutYXScan.OutYxFlag &= ~(1<<i);							//清临时变位标志
					g_OutYXScan.XdCount[i] = 0;								//消抖计时清零

					//赋值
					g_RunYX.Group.OutYX.All &= ~(1<<i);			    			//先将最终遥信的此位清零
					g_RunYX.Group.OutYX.All |= temp_All & (1<<i);				//再将最终遥信的此位赋值
					
				}
			}
			else   //外部遥信变位标志未置位
			{
				g_OutYXScan.OutYxFlag |= 1<<i;	//置临时变位标志
				g_OutYXScan.XdCount[i] = 0;		//消抖计时清零
			}
		}
		else	//当前采集遥信和上次遥信相同，清临时变位标志和计数
		{
			g_OutYXScan.OutYxFlag &= ~(1<<i);		//遥信又恢复,清临时变位标志
			g_OutYXScan.XdCount[i] = 0;			//清消抖计时
		}
	}

}


/**********************************************************************
//函数名称： OutYxFunctionProc
//函数功能： 外部遥信功能处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void OutYxFunctionProc(void)
{
    Uint8 actionflag = 0;
    
    if((g_RunYX.Group.OutYX.Bit.OutYX1 != 0) && (g_OutYxConfig.Yx1 == 1))
    {
        g_RunYX.Group.OutYX.Bit.YX1Action = 1;
        actionflag = 1;
    }
    else
    {
        g_RunYX.Group.OutYX.Bit.YX1Action = 0;
    }
    
    if((g_RunYX.Group.OutYX.Bit.OutYX2 != 0) && (g_OutYxConfig.Yx2 == 1))
    {
        g_RunYX.Group.OutYX.Bit.YX2Action = 1;
        actionflag = 1;
    }
    else
    {
        g_RunYX.Group.OutYX.Bit.YX2Action = 0;
    }
    
    //动作处理
    if(actionflag == 1) 
    {
        ReceiveExportCTL(EXPORTtNUM_1, EXPROTCMD_TRIP);
    }
}


/**********************************************************************
//函数名称： GetFinalAllYxFromRunState
//函数功能： 获得最终遥信
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetFinalAllYxFromRunState(void)
{
    Uint8   n = 0;
    AllYXUnion tempyx;
    
    //SOE标志遥信不需要同步，所以这里特殊处理，先把状态放到一边，然后再还原回去
    tempyx.Group.SysYX.Bit.LoraHaveSOEFlag = g_FinalYX.Group.SysYX.Bit.LoraHaveSOEFlag;
    
    for(n = 0; n < AllYxNum; n++)
    {
        g_FinalYX.IntBuf[n] = g_RunYX.IntBuf[n];
    }
    
    g_FinalYX.Group.SysYX.Bit.LoraHaveSOEFlag = tempyx.Group.SysYX.Bit.LoraHaveSOEFlag;
}


/**********************************************************************
//函数名称： FillUpEventRecordData
//函数功能： 填充事件记录数据
//输入参数： protecttype:事件类型
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void FillUpEventRecordData(Uint8 protecttype)
{
    Uint32 ratio_U = 10;
    Uint32 ratio_I = 100;
    TimeStructType TempTime;
    FloatAllYcUnionType ycbuf;
    
    TempTime = RTC_ReadTime();
    ycbuf = GetInstantaneousData();
    
    g_EventBuf.Buf[g_EventBuf.PWrite].Year = TempTime.Year;
    g_EventBuf.Buf[g_EventBuf.PWrite].Month = TempTime.Month;
    g_EventBuf.Buf[g_EventBuf.PWrite].Day = TempTime.Day;
    g_EventBuf.Buf[g_EventBuf.PWrite].Hour = TempTime.Hour;
    g_EventBuf.Buf[g_EventBuf.PWrite].Minute = TempTime.Minute;
    g_EventBuf.Buf[g_EventBuf.PWrite].Second = TempTime.Second;
    g_EventBuf.Buf[g_EventBuf.PWrite].Msecond = TempTime.Msecond;
    
    g_EventBuf.Buf[g_EventBuf.PWrite].ProtectType = protecttype;
    
    g_EventBuf.Buf[g_EventBuf.PWrite].Ua = ycbuf.Item.Ua * ratio_U;
    g_EventBuf.Buf[g_EventBuf.PWrite].Ub = ycbuf.Item.Ub * ratio_U;
    g_EventBuf.Buf[g_EventBuf.PWrite].Uc = ycbuf.Item.Uc * ratio_U;
    g_EventBuf.Buf[g_EventBuf.PWrite].Ia = ycbuf.Item.Iap * ratio_I;
    g_EventBuf.Buf[g_EventBuf.PWrite].Ib = ycbuf.Item.Ibp * ratio_I;
    g_EventBuf.Buf[g_EventBuf.PWrite].Ic = ycbuf.Item.Icp * ratio_I; 

    g_EventBuf.PWrite = RingBufferPointAddOne(g_EventBuf.PWrite, EVENTRECORDBUFNUM);
}



/**********************************************************************
//函数名称： FinalAllYxChangeHandle
//函数功能： 遥信变位处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void FinalAllYxChangeHandle(void)
{
	Uint8  i,j;
	Uint8  yxpoint=0;
	TimeStructType TempTime;
		
    TempTime = RTC_ReadTime();  				//读RTC时间
    for(j=0;j<AllYxNum;j++)	//扫描遥信组，
    {
        for(i=0;i<16;i++) 	//扫描遥信位
        {
            if((g_FinalYX.IntBuf[j] & (1<<i)) != (g_FinalYXOld.IntBuf[j] & (1<<i)))	//和上次遥信比较
            {
                //更新旧遥信                    
                g_FinalYXOld.IntBuf[j] &= ~(1<<i);				        	//将旧遥信此位清零
                g_FinalYXOld.IntBuf[j] |= g_FinalYX.IntBuf[j] & (1<<i);	//将旧遥信此位赋值         
                
                yxpoint = (j*16+i) & 0xff;	    	//点号	
                
                /*****************SOE记录处理***********************************/
                if(yxpoint != YX_LoraHaveSOEFlag)
                {
                    g_RegSOE.Buf[g_RegSOE.PWrite].Number = yxpoint;    					//点号
                    g_RegSOE.Buf[g_RegSOE.PWrite].State = ((g_FinalYX.IntBuf[j]&(1<<i))>>i);	//报警状态
                    g_RegSOE.Buf[g_RegSOE.PWrite].Msecond = TempTime.Msecond;	     		//毫秒
                    g_RegSOE.Buf[g_RegSOE.PWrite].Second = TempTime.Second;//
                    g_RegSOE.Buf[g_RegSOE.PWrite].Minute = TempTime.Minute;
                    g_RegSOE.Buf[g_RegSOE.PWrite].Hour = TempTime.Hour;
                    g_RegSOE.Buf[g_RegSOE.PWrite].Day = TempTime.Day; 				//日
                    g_RegSOE.Buf[g_RegSOE.PWrite].Month = TempTime.Month;
                    g_RegSOE.Buf[g_RegSOE.PWrite].Year = TempTime.Year; 						//年一个字节
                                        
                    g_RegSOE.PWrite++;               				//SOE写指针加1
                    if(g_RegSOE.PWrite >= MaxSOEBuf)   			//MaxSOEBuf 30
                        g_RegSOE.PWrite = 0;
                    
                    //置位有SOE标志
                    g_FinalYX.Group.SysYX.Bit.LoraHaveSOEFlag = 1;
                }                  

                /******************组织带7字节时标，带8个模拟量值的故障事件信息，只有遥信变1的故障类遥信才生成故障事件信息*********************/										
                if(((g_FinalYX.IntBuf[j]&(1<<i))>>i) != 0) //状态为1的故障遥信才生成故障事件信息
                {						
                    switch(yxpoint)	  
                    {		
                        case YX_OverVoltage: 	
                        case YX_LowVoltage: 	
                        case YX_BreakPhase:	
                        {                                
                            FillUpEventRecordData(yxpoint);							                               
                            break;
                        }
                        default:break;
                    }
                }//故障事件信息处理结束
                                    
            }//有变位标志结束
        }//扫描遥信位结束
    }//扫描遥信组结束
	
}



/**********************************************************************
//函数名称： AllYxTotalHandle
//函数功能： 遥信处理总流程
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void AllYxTotalHandle(void)
{
    OutYxScanHandle();
    OutYxFunctionProc();
    GetFinalAllYxFromRunState();
    FinalAllYxChangeHandle();
    
    //参数修改处理
    if(g_ParaChangeFlag.DIPara == 1)
    {
        Yx_ParaInit();
        Yx_OutYxDataInit();
        g_ParaChangeFlag.DIPara = 0;
    }
}


/**********************************************************************
//函数名称： GetLoraCurentSoeRecord
//函数功能： 读取LORA当前SOE记录
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
SOERecordStruct GetLoraCurentSoeRecord(void)
{
    SOERecordStruct retrecord = {0};
    
    if(g_RegSOE.PReadLora != g_RegSOE.PWrite)
    {
        retrecord = g_RegSOE.Buf[g_RegSOE.PReadLora];
        g_RegSOE.PReadLora = RingBufferPointAddOne(g_RegSOE.PReadLora, MaxSOEBuf);
    }
    
    if(g_RegSOE.PReadLora == g_RegSOE.PWrite) //没有待读取数据，标志清零
    {
        g_FinalYX.Group.SysYX.Bit.LoraHaveSOEFlag = 0;
    }
    
    return retrecord;
}


/**********************************************************************
//函数名称： SoeRecordProc
//函数功能： SOE记录处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SoeRecordProc(void)
{
    SaveSOERecord(&g_RegSOE);    
}


/**********************************************************************
//函数名称： EventRecordProc
//函数功能： 事件记录处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void EventRecordProc(void)
{
    SaveEventRecord(&g_EventBuf);    
}





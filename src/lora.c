#include "lora.h"
#include "lora_api.h"
#include "modbus-RTU.h"
#include "systick.h"
#include "parameter.h"
#include "extendprotocol.h"
#include "led.h"
#include "rs485.h"


//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志

extern LedRunStateStruct g_LedRunState; //运行状态



//************************************************************//
//全局变量定义
//************************************************************//
CUART g_Uart_Lora; //串口缓冲区
LoraStateFlagStruct g_LoraFlag; //LOAR相关标志
LoraInitStruct g_LoraInit; //LORA初始化
LoraParaStruct g_LoraPara; //LORA参数
LoraTimeCountStruct g_LoraTime; //时间计时



/**********************************************************************
//函数名称： LoraClearFreeState
//函数功能： 清零空闲状态 ，注意：操作模块后都需要清零空闲状态
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraClearFreeState(void)
{
    g_LoraFlag.Freeflag = FALSE;
    g_LoraFlag.FreeflagCount = 0;
    g_LoraFlag.FreeState = FALSE;    
}



/**********************************************************************
//函数名称： LoraClearFreeState
//函数功能： 清零空闲状态
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraSendData(void)
{
    LoraClearFreeState();
    LoraStartSendData(&g_Uart_Lora);
}


/**********************************************************************
//函数名称： LoraSetParameter
//函数功能： 设置参数
//输入参数： para: LoraParaUnion参数结构体
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraSetParameter(LoraWorkParaUnion para)
{
    Uint8 cmdbuf[LORAWORKPARA_BUFLEN + 3] = {0xC2};
    
    memcpy(&cmdbuf[1], para.Buf, LORAWORKPARA_BUFLEN);
    PutDataToRingBuff(&g_Uart_Lora.TxBuff, cmdbuf, LORAWORKPARA_BUFLEN + 1); //C2 + 参数
    LoraSendData();
}


/**********************************************************************
//函数名称： LoraGetParameter
//函数功能： 发送读取参数命令
//输入参数： 
//输出参数： para: LoraParaUnion参数结构体
//返回值：TRUE:成功， FALSE:失败
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 LoraGetParameter(LoraWorkParaUnion *para)
{
    Uint8 cmdbuf[5] = {0xC1, 0xC1, 0xC1};
    Uint8 flag = TRUE;
    
    g_Uart_Lora.RxBuff.P_Read = 0;
    g_Uart_Lora.RxBuff.P_Write = 0;
    g_Uart_Lora.RxBuff.DataLength = 0;
    PutDataToRingBuff(&g_Uart_Lora.TxBuff, cmdbuf, 3);
    LoraSendData();
    
    return flag;
}


/**********************************************************************
//函数名称： LoraGetVersion
//函数功能： 读取版本
//输入参数： 
//输出参数： buf: 版本BUF
//返回值：TRUE:成功， FALSE:失败
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 LoraGetVersion(Uint8 *buf)
{
    Uint8 cmdbuf[5] = {0xC3, 0xC3, 0xC3};
    Uint8 flag = TRUE;
    
    g_Uart_Lora.RxBuff.P_Read = 0;
    g_Uart_Lora.RxBuff.P_Write = 0;
    g_Uart_Lora.RxBuff.DataLength = 0;
    PutDataToRingBuff(&g_Uart_Lora.TxBuff, cmdbuf, 3);
    LoraSendData();
    
    return flag;
}


/**********************************************************************
//函数名称： LoraSetMode
//函数功能： 设置工作模式
//输入参数： mode:工作模式,见LoraModeList
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraSetMode(Uint8 mode)
{
    switch(mode)
    {
        case LORA_MODE_TRANSMITE: //传输模式
        {
            LoraSetMxState(LORA_MODE_M0, LORA_MODE_MX_LOW);
            LoraSetMxState(LORA_MODE_M1, LORA_MODE_MX_LOW);
            break;
        }
        case LORA_MODE_RSSI: //RSSI模式
        {
            LoraSetMxState(LORA_MODE_M0, LORA_MODE_MX_HIGH);
            LoraSetMxState(LORA_MODE_M1, LORA_MODE_MX_LOW);
            break;
        }
        case LORA_MODE_CONFIG: //配置模式
        {
            LoraSetMxState(LORA_MODE_M0, LORA_MODE_MX_LOW);
            LoraSetMxState(LORA_MODE_M1, LORA_MODE_MX_HIGH);
            break;
        }
        case LORA_MODE_SLEEP: //休眠模式
        {
            LoraSetMxState(LORA_MODE_M0, LORA_MODE_MX_HIGH);
            LoraSetMxState(LORA_MODE_M1, LORA_MODE_MX_HIGH);
            break;
        }
        default:
            break;
    }
    
    //清零状态
    LoraClearFreeState();
}


/**********************************************************************
//函数名称： Lora_ParaInit
//函数功能： LORA参数初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Lora_ParaInit(void)
{  
    g_LoraPara.LoraAddr = g_AllParameter.CommonPara.LoraAddr;
    g_LoraPara.LoraChannel = g_AllParameter.CommonPara.LoraChannel;
    g_LoraPara.LoraDstAddr = g_AllParameter.CommonPara.LoraDstAddr;
    g_LoraPara.LoraDstChannel = g_AllParameter.CommonPara.LoraDstChannel;
}


/**********************************************************************
//函数名称： LoraParaConfig
//函数功能： 配置参数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraParaConfig(void)
{    
    LoraWorkParaUnion setpara;
    LoraWorkParaUnion readpara;
    Uint16 maxcount = 5000;
    
    switch(g_LoraInit.Step)
    {
        case 0: //设置模式
        {
            LoraSetMode(LORA_SETMODE);
            g_LoraInit.Step++;
            g_LoraInit.Msecond = 0; //步骤改变时，计时清零
            break;
        }
        case 1: //延时等待AUX
        {
            if((g_LoraInit.Msecond > 1000)) 
            {
                g_LoraInit.Step++;
                g_LoraInit.Msecond = 0;
            }                
            break;
        }
        case 2: //读取版本信息
        {
            LoraGetVersion(g_LoraFlag.LoraVersion);
            g_LoraInit.Step++;
            g_LoraInit.Msecond = 0; 
            break;
        }
        case 3: //接收数据，等待AUX
        {
            if(((g_Uart_Lora.RxBuff.Data[0] == 0xC3) && (g_Uart_Lora.RxBuff.DataLength >= 4))
                && (g_LoraFlag.FreeState == TRUE))
            {
                memcpy(g_LoraFlag.LoraVersion, &g_Uart_Lora.RxBuff.Data[1], 3);
                g_LoraInit.Step++;
                g_LoraInit.Msecond = 0;            
            }
            else
            {
                if(g_LoraInit.Msecond > maxcount) //重新配置
                {
                    g_LoraInit.Step = 0;
                    g_LoraInit.Msecond = 0;
                }
            }
            break;
        }
        case 4: //设置参数
        {
            Lora_ParaInit();
            //地址
            setpara.Group.AddrH = 0;//g_LoraPara.LoraAddr >> 8;
            setpara.Group.AddrL = 0;//g_LoraPara.LoraAddr & 0xFF;
            //速率
            setpara.Group.Sped.All = LORAPARA_SPED;
            //通道
            setpara.Group.Chan = g_LoraPara.LoraChannel;
            //OPTION
            setpara.Group.Option.All = LORAPARA_OPTION; 
            
            LoraSetParameter(setpara);
            g_LoraInit.Step++;
            g_LoraInit.Msecond = 0;
            break;
        }
        case 5: //延时等待AUX
        {
            if(g_LoraFlag.FreeState != TRUE)
            {
                if(g_LoraInit.Msecond > maxcount) //重新配置
                {
                    g_LoraInit.Step = 0;
                    g_LoraInit.Msecond = 0;
                }
            }
            else
            {
                g_LoraInit.Step++;
                g_LoraInit.Msecond = 0;
            }
            break;
        }
        case 6: //读取参数
        {
            LoraGetParameter(&readpara);
            g_LoraInit.Step++;
            g_LoraInit.Msecond = 0;
        }
        case 7: //接收数据，等待AUX
        {
            if(((g_Uart_Lora.RxBuff.Data[0] == 0xC0) && (g_Uart_Lora.RxBuff.DataLength >= (1 + LORAWORKPARA_BUFLEN)))
                && (g_LoraFlag.FreeState == TRUE))
            {
                memcpy(g_LoraFlag.WorkPara, &g_Uart_Lora.RxBuff.Data[1], LORAWORKPARA_BUFLEN);
                g_LoraInit.Step++;
                g_LoraInit.Msecond = 0;
                
            }
            else
            {
                if(g_LoraInit.Msecond > maxcount) //重新配置
                {
                    g_LoraInit.Step = 0;
                    g_LoraInit.Msecond = 0;
                }
            }            
            break;
        }
        case 8: //设置正常工作模式
        {
            LoraSetMode(LORA_WORKMODE);
            g_LoraInit.Step++;
            g_LoraInit.Msecond = 0;
            break;
        }
        case 9: //延时等待AUX
        {
            if(g_LoraFlag.FreeState != TRUE)
            {
                if(g_LoraInit.Msecond > maxcount) //重新配置
                {
                    g_LoraInit.Step = 0;
                    g_LoraInit.Msecond = 0;
                }
            }
            else  //配置完成
            {
                //清零接收缓冲区
                g_Uart_Lora.RxBuff.P_Read = 0;
                g_Uart_Lora.RxBuff.P_Write = 0;
                g_Uart_Lora.RxBuff.DataLength = 0;
                
                //置位初始化完成标志
                g_LoraInit.InitFlag = 1;
                g_LoraInit.Msecond = 0;
            }
            break;
        }        
        default:
            break;
    }
}


/**********************************************************************
//函数名称： LoraCommunicationProcess
//函数功能： LORA通信处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraCommunicationProcess(void)
{    
    Uint8 txbuf[UART_DATA_BUFF_COUNT + 2] = {0}; //前面三个字节是LORA发送结构的目标地址和目标信道
    Uint32 txbuflen = 0;    
    
    if(g_Uart_Lora.SendState != FALSE) //正在发送数据
    {
        return;
    }
    
    if(g_LoraFlag.FreeState != TRUE) //模块处于繁忙状态
    {
        return;
    }
    
    //处理接收数据
    txbuflen = 0;    
    if(ExtProtocol_FrameProcess(1, g_LoraPara.LoraAddr, &g_Uart_Lora.RxBuff, &txbuf[0], &txbuflen) == TRUE)
    {       
        PutDataToRingBuff(&g_Uart_Lora.TxBuff, txbuf, txbuflen);
        RS485SendPrintData(txbuf, txbuflen); //打印数据
        LoraSendData(); 

        //置位LORA指示灯
        g_LedRunState.LoraRunFlag = LedState_RUN;
    }    
}


/**********************************************************************
//函数名称： LoraTaskProcess
//函数功能： LORA任务处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraTaskProcess(void)
{   
    if(g_LoraInit.InitFlag != 1)
    {
        LoraParaConfig();
    }
    else
    {
        LoraCommunicationProcess();
        
        if(g_LoraTime.RxWaitDelay_ms > LORA_RXWAITDELAYMAX) //接收超时处理
        {
            g_LoraTime.RxWaitDelay_ms = 0;             
            g_Uart_Lora.RxBuff.DataLength = 0;            
        }
    }
    
    //处理LORA参数修改
    if(g_LoraFlag.FreeState == TRUE)
    {
        if(g_ParaChangeFlag.LoraPara == 1)
        {
            g_ParaChangeFlag.LoraPara = 0;
            g_LoraInit.InitFlag = 0; //清零初始化标志，重新配置参数
            g_LoraInit.Step = 0;
        }  
    }
}


/**********************************************************************
//函数名称： LoraFreeStateCountTimeProc
//函数功能： LORA空闲状态处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraFreeStateCountTimeProc(void)
{
    Uint32 freemax = 10; 
    
    if(g_LoraFlag.Freeflag == TRUE)
    {
        if(++g_LoraFlag.FreeflagCount > freemax) //持续一段时间则置位空闲状态
        {
            g_LoraFlag.FreeflagCount = freemax;
            g_LoraFlag.FreeState = TRUE;
        }
    }
    else
    {
        g_LoraFlag.FreeflagCount = 0;
    }
}





#include "rs485.h"
#include "modbus-RTU.h"
#include "rs485_api.h"
#include "parameter.h"


//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数



//************************************************************//
//全局变量定义
//************************************************************//
CUART g_Uart_Rs485; //串口
RS485TimeCountStruct g_RS485TimeCount;//时间计时

CRingBuff g_RS485PrintBuf; //打印缓冲区
Uint8 g_RS485PrintFlag = FALSE; //打印标志    TRUE--打印模式


/**********************************************************************
//函数名称： RS485SendPrintData
//函数功能： 发送打印数据
//输入参数： buf:数据BUF,  buflen:数据长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void RS485SendPrintData(Uint8 *buf, Uint32 buflen)
{
    PutDataToRingBuff(&g_RS485PrintBuf, buf, buflen);
}


/**********************************************************************
//函数名称： RS485SendData
//函数功能： 发送数据
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void RS485SendData(void)
{
    RS485SetTxRxMode(RS485MODE_TX);
    RS485StartSendData(&g_Uart_Rs485);
}


/**********************************************************************
//函数名称： RS485TaskProcess
//函数功能： 485任务处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void RS485TaskProcess(void)
{
    Uint8 rxbuf[UART_DATA_BUFF_COUNT + 2] = {0};
    Uint32 rxbuflen = 0;
    Uint8 txbuf[UART_DATA_BUFF_COUNT + 2] = {0};
    Uint32 txbuflen = 0;
    
    if(g_Uart_Rs485.SendState != FALSE)
    {
        return;
    }
    
    rxbuflen = 0;
    Modbus_FindValidFrame(&g_Uart_Rs485.RxBuff, g_AllParameter.CommonPara.DeviceAddr, rxbuf, &rxbuflen);
    
    if(rxbuflen > 0) //接收到正确帧
    {
        txbuflen = 0;
        Modbus_Process(rxbuf, rxbuflen, txbuf, &txbuflen);
        PutDataToRingBuff(&g_Uart_Rs485.TxBuff, txbuf, txbuflen);
        RS485SendData();
    }
    else
    {
        if((g_RS485PrintFlag == TRUE) && (g_RS485PrintBuf.P_Write != g_RS485PrintBuf.P_Read)) //有打印数据要发送
        {
            txbuflen = GetRingBuffDataLength(&g_RS485PrintBuf);
            for(Uint32 n = 0; n < txbuflen; n++)
            {
                g_Uart_Rs485.TxBuff.Data[g_Uart_Rs485.TxBuff.P_Write] = g_RS485PrintBuf.Data[g_RS485PrintBuf.P_Read];
                g_Uart_Rs485.TxBuff.P_Write = RingBufferPointAddOne(g_Uart_Rs485.TxBuff.P_Write, UART_DATA_BUFF_COUNT);
                g_RS485PrintBuf.P_Read = RingBufferPointAddOne(g_RS485PrintBuf.P_Read, UART_DATA_BUFF_COUNT);
            }
            RS485SendData();
        }
    }
    
    if(g_RS485TimeCount.RS485_RxWaitDelay_ms > RS485_RXWAITDEALYMAX) //超时清除接收数据
    {
        g_RS485TimeCount.RS485_RxWaitDelay_ms = 0;        
        g_Uart_Rs485.RxBuff.DataLength = 0;
    }
}


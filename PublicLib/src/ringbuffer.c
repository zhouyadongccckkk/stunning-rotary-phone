#include "ringbuffer.h"




/**********************************************************************
//函数名称： RingBufferPointAddOne
//函数功能： 环形缓冲区指针加1处理
//输入参数： point:环形缓冲区指针,  bufmaxlen:BUF最大长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint32 RingBufferPointAddOne(Uint32 point, Uint32 bufmaxlen)
{
    Uint32 value = 0;
    
    value = point + 1;
    if(value >= bufmaxlen)
    {
        value = 0;
    }
    
    return value;
}



/**********************************************************************
//函数名称： PutDataToRingBuff
//函数功能： 填充数据到环形缓冲区
//输入参数： pRingBuff:待填充的环形缓冲区,   srcbuf:数据源,   buflen:数据长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void PutDataToRingBuff(CRingBuff *pRingBuff, Uint8 *srcbuf, Uint32 buflen)
{
    for(Uint32 n = 0; n < buflen; n++)
    {
        pRingBuff->Data[pRingBuff->P_Write] = srcbuf[n];
        pRingBuff->P_Write = RingBufferPointAddOne(pRingBuff->P_Write, UART_DATA_BUFF_COUNT);
        pRingBuff->DataLength++;
    }
}


/**********************************************************************
//函数名称： GetRingBuffDataLength
//函数功能： 获取环形缓冲区数据长度
//输入参数： pRingBuff:环形缓冲区
//输出参数： 
//返回值：长度
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint32 GetRingBuffDataLength(CRingBuff *pRingBuff)
{
    Uint32 length = 0;
    
    if(pRingBuff->P_Write >= pRingBuff->P_Read)
    {
        length = pRingBuff->P_Write - pRingBuff->P_Read;
    }
    else
    {
        length = pRingBuff->P_Write + UART_DATA_BUFF_COUNT - pRingBuff->P_Read;
    }
    
    return length;
}





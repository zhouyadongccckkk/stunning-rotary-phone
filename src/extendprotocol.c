#include "extendprotocol.h"
#include "modbus-RTU.h"




//CRC表
static const Uint8 CRCHi[256] = {	
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41,	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,	0x80, 0x41,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1,	0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,	0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40,	0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,	0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,	0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,	0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0, 0x80, 0x41,	0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,	0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
	0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,	0x01, 0xC0, 0x80, 0x41,
	0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,	0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
	0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,	0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
};
static const Uint8 CRCLo[256] = {	
	0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,	0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
	0xCC, 0x0C, 0x0D, 0xCD,	0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,	0x08, 0xC8,
	0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,	0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
	0x14, 0xD4,	0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,	0x11, 0xD1, 0xD0, 0x10,
	0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,	0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
	0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,	0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
	0x28, 0xE8, 0xE9, 0x29,	0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,	0xEC, 0x2C,
	0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,	0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
	0xA0, 0x60,	0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,	0xA5, 0x65, 0x64, 0xA4,
	0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,	0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
	0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,	0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
	0xB4, 0x74, 0x75, 0xB5,	0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,	0x70, 0xB0,
	0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,	0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
	0x9C, 0x5C,	0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,	0x99, 0x59, 0x58, 0x98,
	0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,	0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
	0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,	0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};

    
/**********************************************************************
//函数名称： ExtProtocol_CRC16
//函数功能： 计算CRC
//输入参数： pBuf：数据BUF， Count：数据个数
//输出参数： 
//返回值：CRC
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 ExtProtocol_CRC16(const Uint8 * const pBuf, const Uint8 Count)
{
	Uint8 uchCRCHi = 0xff; 
	Uint8 uchCRCLo = 0xff; 
	Uint8 uIndex;
	Uint32 i;
	const Uint8 *p;

	p = pBuf;
	i = Count;
	while (i--)
	{
	 	uIndex = uchCRCHi ^ *(p++);
	 	uchCRCHi = uchCRCLo ^ CRCHi[uIndex];
	 	uchCRCLo = CRCLo[uIndex];
	}
	   
	return (uchCRCHi * 256 | uchCRCLo);
} 


/**********************************************************************
//函数名称： ExtProtocol_GetData_Uint16
//函数功能： 从BUF获取Uint16
//输入参数： pDest：数据BUF
//输出参数： 
//返回值：Uint16
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 ExtProtocol_GetData_Uint16(Uint8 *pDest)
{
	return(*pDest * 256 + *(pDest + 1));
}


/**********************************************************************
//函数名称： ExtProtocol_PutData_Uint16
//函数功能： 把Uint16填入BUF
//输入参数： Data：CRC，   pDest：BUF
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ExtProtocol_PutData_Uint16(const Uint16 Data, Uint8 * const pDest)
{
	*(pDest + 0) = Data >> 8;
	*(pDest + 1) = Data & 0xff;
}


/**********************************************************************
//函数名称： ExtProtocol_GetHeaderFromBuf
//函数功能： BUF转帧头
//输入参数： buf:数据BUF
//输出参数： 
//返回值： 帧头
//开发者及日期：
//更改记录： 
**********************************************************************/
ExtProtocolHeadStruct ExtProtocol_GetHeaderFromBuf(Uint8 *buf)
{
    ExtProtocolHeadStruct header;
    
    header.HeaderH = buf[ADDR_HeaderH];
    header.HeaderL = buf[ADDR_HeaderL];
    header.Type = buf[ADDR_Type];
    header.RelayInfo = buf[ADDR_RelayInfo];
    header.RelayAddr[0] = ExtProtocol_GetData_Uint16(&buf[ADDR_RelayAddr1]);
    header.RelayAddr[1] = ExtProtocol_GetData_Uint16(&buf[ADDR_RelayAddr2]);
    header.RelayAddr[2] = ExtProtocol_GetData_Uint16(&buf[ADDR_RelayAddr3]);
    header.DstAddr = ExtProtocol_GetData_Uint16(&buf[ADDR_DstAddr]);
    header.SrcAddr = ExtProtocol_GetData_Uint16(&buf[ADDR_SrcAddr]);
    header.DataLen = ExtProtocol_GetData_Uint16(&buf[ADDR_DataLen]);
    header.CRC = ExtProtocol_GetData_Uint16(&buf[ADDR_CRC]);
    
    return header;
}


/**********************************************************************
//函数名称： ExtProtocol_HeaderDataToBuf
//函数功能： 帧头转BUF
//输入参数： header:帧头， 
//输出参数： buf:数据BUF
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ExtProtocol_HeaderDataToBuf(ExtProtocolHeadStruct header, Uint8 *buf)
{
    buf[ADDR_HeaderH] = header.HeaderH;
    buf[ADDR_HeaderL] = header.HeaderL;
    buf[ADDR_Type] = header.Type;
    buf[ADDR_RelayInfo] = header.RelayInfo;
    ExtProtocol_PutData_Uint16(header.RelayAddr[0], &buf[ADDR_RelayAddr1]);
    ExtProtocol_PutData_Uint16(header.RelayAddr[1], &buf[ADDR_RelayAddr2]);
    ExtProtocol_PutData_Uint16(header.RelayAddr[2], &buf[ADDR_RelayAddr3]);
    ExtProtocol_PutData_Uint16(header.DstAddr, &buf[ADDR_DstAddr]);
    ExtProtocol_PutData_Uint16(header.SrcAddr, &buf[ADDR_SrcAddr]);
    ExtProtocol_PutData_Uint16(header.DataLen, &buf[ADDR_DataLen]);
    ExtProtocol_PutData_Uint16(header.CRC, &buf[ADDR_CRC]);    
}


/**********************************************************************
//函数名称： ExtProtocol_CalHeadBufCRC
//函数功能： 计算帧头BUF的CRC
//输入参数： buf:帧头BUF
//输出参数： 
//返回值： CRC
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 ExtProtocol_CalHeadBufCRC(Uint8 *buf)
{
    Uint16 retcrc = 0;
    
    retcrc = ExtProtocol_CRC16(&buf[2], EXTPROTOCOL_HEADLEN - 4);

    return retcrc;
}


/**********************************************************************
//函数名称： ExtProtocol_DealWithHeadCRC
//函数功能： 处理帧头CRC
//输入参数： header:帧头
//输出参数： 
//返回值： 帧头
//开发者及日期：
//更改记录： 
**********************************************************************/
ExtProtocolHeadStruct ExtProtocol_DealWithHeadCRC(ExtProtocolHeadStruct header)
{
    ExtProtocolHeadStruct retheader;
    Uint8 buf[EXTPROTOCOL_HEADLEN] = {0};
    
    retheader = header;
    
    //计算CRC
    ExtProtocol_HeaderDataToBuf(retheader, buf);
    retheader.CRC = ExtProtocol_CalHeadBufCRC(buf);
    
    return retheader;
}


/**********************************************************************
//函数名称： ExtProtocol_FindValidRequestFrame
//函数功能： 找到有效帧
//输入参数： pRingBuff:环形BUF  
//输出参数： header:帧头   databuf:数据BUF,   datalen:数据长度
//返回值： FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 ExtProtocol_FindValidRequestFrame(CRingBuff *pRingBuff, ExtProtocolHeadStruct *header, Uint8 *databuf, Uint32 *datalen)
{
    Uint32 k=0;
	Uint32 *pUnHandled_DataLength,*pWritePostion;
	Uint32 ReadPostion=0;
	Uint8  TempBuff[UART_DATA_BUFF_COUNT];
    Uint32 TempBufflength = 0;
	Uint8  Flag_FindValidFrame = TRUE;
    Uint16 framecrc = 0, calcrc = 0;
    Uint16 rxdatalen = 0;
    	
	pUnHandled_DataLength = &(pRingBuff->DataLength);
	pWritePostion = &(pRingBuff->P_Write);
						
	while(1)
	{
		if(*pUnHandled_DataLength < 18)  //长度小于帧头长度，退出	
			break;		
		
		if(*pWritePostion >= *pUnHandled_DataLength)
			ReadPostion = *pWritePostion - *pUnHandled_DataLength;
		else
			ReadPostion = *pWritePostion + UART_DATA_BUFF_COUNT - *pUnHandled_DataLength;
		
        if(pRingBuff->Data[ReadPostion] == EXTPROTOCOL_STARTDATA) 
        {
            TempBufflength = *pUnHandled_DataLength;
            for(k = 0;k < TempBufflength;k++)
            {
                TempBuff[k] = pRingBuff->Data[ReadPostion];
                ReadPostion = RingBufferPointAddOne(ReadPostion, UART_DATA_BUFF_COUNT);                            
            }
            
            if(TempBuff[1] == EXTPROTOCOL_STARTDATA)
            {
                framecrc = ExtProtocol_GetData_Uint16(&TempBuff[ADDR_CRC]);
                calcrc = ExtProtocol_CalHeadBufCRC(TempBuff);                                
                
                if(framecrc == calcrc) //CRC相等
                {
                    rxdatalen = ExtProtocol_GetData_Uint16(&TempBuff[ADDR_DataLen]); //数据区长度
                    if(TempBufflength >= (rxdatalen + EXTPROTOCOL_HEADLEN))
                    {
                        *header = ExtProtocol_GetHeaderFromBuf(TempBuff); //得到数据头
                        memcpy(databuf, &TempBuff[EXTPROTOCOL_HEADLEN], rxdatalen); //得到数据区数据
                        *datalen = rxdatalen;
                        
                        *pUnHandled_DataLength -= (rxdatalen + EXTPROTOCOL_HEADLEN); //环形缓冲区数据处理
                        
                        Flag_FindValidFrame = TRUE;
                    }
                    else //还没有接收到足够数据，直接返回
                    {
                        return FALSE;
                    }
                    
                }
                else
                {
                    Flag_FindValidFrame = FALSE;
                }
            }
            else
            {                    
                Flag_FindValidFrame = FALSE;
            }                                 
        }            
        else
        {
            Flag_FindValidFrame = FALSE;
        }
        
        if(Flag_FindValidFrame == FALSE)
        {
            (*pUnHandled_DataLength)--;				
        }
        else
        {
            return TRUE; //找到正确帧，返回
        }
	} 
    
    return FALSE;     
}


/**********************************************************************
//函数名称： ExtProtocol_GetResponseFrameHead
//函数功能： 得到应答帧头
//输入参数： header:帧头    datalen:数据区长度
//输出参数： 
//返回值： 应答帧头
//开发者及日期：
//更改记录： 
**********************************************************************/
ExtProtocolHeadStruct ExtProtocol_GetResponseFrameHead(ExtProtocolHeadStruct header, Uint16 datalen)
{
    ExtProtocolHeadStruct respheader;
    
    respheader = header;   
    
    //已经完成中继数置零    
    respheader.RelayInfo = header.RelayInfo & 0xF0;
    
    //中继地址处理
    if(respheader.RelayInfo == 0x20) //两级中继
    {
        respheader.RelayAddr[0] = header.RelayAddr[1];
        respheader.RelayAddr[1] = header.RelayAddr[0];
    }
    else if(respheader.RelayInfo == 0x30) //三级中继
    {
        respheader.RelayAddr[0] = header.RelayAddr[2];
        respheader.RelayAddr[2] = header.RelayAddr[0];
    }
    
    //源地址和目的地址互换
    respheader.DstAddr = header.SrcAddr;
    respheader.SrcAddr = header.DstAddr;
    
    //数据区长度
    respheader.DataLen = datalen;
    
    //计算CRC
    respheader = ExtProtocol_DealWithHeadCRC(respheader);

    return respheader;
}


/**********************************************************************
//函数名称： ExtProtocol_GetRelayTransitFrameHead
//函数功能： 得到中继转发帧头
//输入参数： header:帧头    
//输出参数： 
//返回值： 帧头
//开发者及日期：
//更改记录： 
**********************************************************************/
ExtProtocolHeadStruct ExtProtocol_GetRelayTransitFrameHead(ExtProtocolHeadStruct header)
{
    ExtProtocolHeadStruct retheader;
    
    retheader = header;
    retheader.RelayInfo += 0x01;  //已经完成中继数加一
    retheader = ExtProtocol_DealWithHeadCRC(retheader); //处理帧头CRC
    
    return retheader;
}


/**********************************************************************
//函数名称： ExtProtocol_AddFrameHead
//函数功能： 添加帧头
//输入参数： header:帧头    buf:数据BUF    buflen:BUF长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ExtProtocol_AddFrameHead(ExtProtocolHeadStruct header, Uint8 *buf, Uint32 *buflen)
{   
    ExtProtocol_HeaderDataToBuf(header, buf);
    (*buflen) += EXTPROTOCOL_HEADLEN;
}


/**********************************************************************
//函数名称： ExtProtocol_FrameProcess
//函数功能： 帧处理
//输入参数： devaddr:设备地址    moduleaddr:模块地址    pRingBuff:环形缓冲区   
//输出参数： buf:
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 ExtProtocol_FrameProcess(Uint8 devaddr, Uint16 moduleaddr, CRingBuff *pRingBuff, Uint8 *dstbuf, Uint32 *dstbuflen)
{
    Uint8 ret = FALSE;
    ExtProtocolHeadStruct header = {0};
    Uint8 rxbuf[UART_DATA_BUFF_COUNT + 2] = {0}; 
    Uint32 rxbuflen = 0;
    Uint8 respflag = 0;
    
    if(ExtProtocol_FindValidRequestFrame(pRingBuff, &header, rxbuf, &rxbuflen) == TRUE)
    {        
        if((((header.RelayInfo >> 4) & 0x0F) > (header.RelayInfo & 0x0F))  //中继还没有完成，
             && (header.RelayAddr[header.RelayInfo & 0x0F] == moduleaddr)) //且需要中继的地址是模块地址
        {
            header = ExtProtocol_GetRelayTransitFrameHead(header);            
            memcpy(&dstbuf[EXTPROTOCOL_HEADLEN], rxbuf, rxbuflen); //复制数据区的数据     
            (*dstbuflen) += rxbuflen;             
            respflag = 1;    
        }
        else if((((header.RelayInfo >> 4) & 0x0F) == (header.RelayInfo & 0x0F)) //已经完成中继
                 && (header.DstAddr == moduleaddr)) //并且目的地址是模块地址
        {
            if(Modbus_CheckFrameValid(rxbuf, rxbuflen, devaddr) == TRUE)
            {                
                Modbus_Process(rxbuf, rxbuflen, &dstbuf[EXTPROTOCOL_HEADLEN], dstbuflen); //解包数据处理
                header = ExtProtocol_GetResponseFrameHead(header, *dstbuflen); //得到应答帧头               
                respflag = 1;                           
            }
        }
        else  //其他情况，忽略该数据
        {
        
        }            
    }
    
    if(respflag == 1) //需要发送数据,把帧头加上
    {
        ret = TRUE;
        ExtProtocol_AddFrameHead(header, dstbuf, dstbuflen);
    }

    return ret;
}



#include "historydata.h"
#include "rtc.h"
#include "at24cxx.h"
#include "energy.h"


//************************************************************//
//全局变量定义
//************************************************************//
TimeStructType g_LastHourFreezeRTC = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFFFF}; //上次小时冻结时间



/**********************************************************************
//函数名称： HistoryIndexAddOneProc
//函数功能： 历史索引加1处理
//输入参数： index:索引,  maxnum:最大值
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void HistoryIndexAddOneProc(HistoryIndexStruct *index, Uint16 maxnum)
{
    index->ReportAll++;
    if(index->ReportAll > maxnum)
    {
        index->ReportAll = maxnum;
    }
    
    index->CurrentRead++;
    if(index->CurrentRead > maxnum)
    {
        index->CurrentRead %= maxnum;
    }
}


/**********************************************************************
//函数名称： GetHistoryDataIndex
//函数功能： 读取索引
//输入参数： indexaddr:索引地址
//输出参数： 
//返回值：index:索引
//开发者及日期：
//更改记录： 
**********************************************************************/
HistoryIndexStruct GetHistoryDataIndex(Uint32 indexaddr)
{
    HistoryIndexStruct index = {0};
    
    Eeprom_ReadData(indexaddr, (Uint8 *)&index, HISTORYINDEX_LENGTH);
    
    return index;
}


/**********************************************************************
//函数名称： SaveHistoryDataIndex
//函数功能： 保存索引
//输入参数： index:索引
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveHistoryDataIndex(Uint32 indexaddr, HistoryIndexStruct index)
{
    Eeprom_WriteData(indexaddr, (Uint8 *)&index, HISTORYINDEX_LENGTH);
}


/**********************************************************************
//函数名称： FillUpHourFreezeData
//函数功能： 填充小时冻结数据
//输入参数： buf:数据BUF结构体 , clock:时间
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void FillUpHourFreezeData(HourFreezeStruct *buf, TimeStructType clock)
{
    EnergyStuctUint32 energybuf = {0};   
    
    GetEnergyDataKwh100(&energybuf);
    
    buf->Year = clock.Year;
    buf->Month = clock.Month;
    buf->Day = clock.Day;
    buf->Hour = clock.Hour;
    buf->Minute = clock.Minute;
    buf->Second = clock.Second;
    buf->Msecond = clock.Msecond;
    
    buf->ZX_PEnergySum = energybuf.ZX_PEnergySum;
    buf->ZX_PEnergyA = energybuf.ZX_PEnergyA;
    buf->ZX_PEnergyB = energybuf.ZX_PEnergyB;
    buf->ZX_PEnergyC = energybuf.ZX_PEnergyC;
    buf->FX_PEnergySum = energybuf.FX_PEnergySum;
    buf->FX_PEnergyA = energybuf.FX_PEnergyA;
    buf->FX_PEnergyB = energybuf.FX_PEnergyB;
    buf->FX_PEnergyC = energybuf.FX_PEnergyC;   
}


/**********************************************************************
//函数名称： SaveHourFreezeData
//函数功能： 保存小时冻结
//输入参数： clock:当前时间
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveHourFreezeData(TimeStructType clock)
{
    HourFreezeStruct buf = {0};
    HistoryIndexStruct index = {0};
    Uint32 eepaddr = 0;
    
    FillUpHourFreezeData(&buf, clock);
    
    index = GetHistoryDataIndex(EEP_HourFreezeIndex);
    eepaddr = index.CurrentRead * HOURFREEZE_LENGTH + EEP_HourFreezeData;
    Eeprom_WriteData(eepaddr, (Uint8 *)&buf, HOURFREEZE_LENGTH);    
    
    //索引处理
    HistoryIndexAddOneProc(&index, HOURFREEZE_MAXNUM);    
    SaveHistoryDataIndex(EEP_HourFreezeIndex, index);
}



/**********************************************************************
//函数名称： ClearHourFreezeData
//函数功能： 清零小时冻结
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ClearHourFreezeData(void)
{
    HistoryIndexStruct index = {0, 0};
    
    SaveHistoryDataIndex(EEP_HourFreezeIndex, index);
}


/**********************************************************************
//函数名称： GetHourFreezeNumber
//函数功能： 读取小时冻结总条数
//输入参数： 
//输出参数： 
//返回值：value:条数
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 GetHourFreezeNumber(void)
{
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_HourFreezeIndex);
    
    return index.ReportAll;
}


/**********************************************************************
//函数名称： GetHourFreeze
//函数功能： 读取小时冻结记录
//输入参数： num:第n条(1-N),  buf：记录结构体
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetHourFreeze(Uint16 num, HourFreezeStruct *buf)
{
    Uint16 order = 0;
    Uint32 eepaddr = 0;
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_HourFreezeIndex);
    
    if(num > index.ReportAll) //无记录
    {
        memset(buf, 0, HOURFREEZE_LENGTH);
    }
    else
    {
        if(index.ReportAll == HOURFREEZE_MAXNUM)
        {
            order = (index.CurrentRead + num - 1) % HOURFREEZE_MAXNUM;            
        }
        else
        {
            order = num - 1;
        }
        
        eepaddr = order * HOURFREEZE_LENGTH + EEP_HourFreezeData;
        Eeprom_ReadData(eepaddr, (Uint8 *)buf, HOURFREEZE_LENGTH);    
    }
}



/**********************************************************************
//函数名称： HistoryEnergyDataProc
//函数功能： 历史电量数据处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void HistoryEnergyDataProc(void)
{
    TimeStructType clock;
    
    clock = RTC_ReadTime();
    
    if(g_LastHourFreezeRTC.Year == 0xFF) //上电处理
    {
        g_LastHourFreezeRTC = clock;
        return;
    }
    
    if((g_LastHourFreezeRTC.Hour != clock.Hour) && (clock.Minute == 0))
    {
        g_LastHourFreezeRTC = clock;
        g_LastHourFreezeRTC.Second = 0; //整点冻结时 秒按照零处理 ys20201219
        SaveHourFreezeData(g_LastHourFreezeRTC);      
    }
}


/**********************************************************************
//函数名称： SaveSOERecord
//函数功能： 保存SOE记录
//输入参数： buf:记录数据BUF
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveSOERecord(RegSOEStructType *soebuf)
{    
    Uint8 i=0,flag=0;	
    HistoryIndexStruct SOEOrder = {0};
    Uint32 eepaddr = 0;	
    Uint8 readflag = 0;  
    
    while(soebuf->PReadEEP != soebuf->PWrite)
	{
        if(readflag == 0)
        {
            readflag = 1;
            SOEOrder = GetHistoryDataIndex(EEP_SOERecordIndex);
        }
        
        flag=1;   
        eepaddr = SOEOrder.CurrentRead * SOERECORD_LENGTH + EEP_SOERecordData;
        Eeprom_WriteData(eepaddr, (Uint8 *)&soebuf->Buf[soebuf->PReadEEP], SOERECORD_LENGTH);                
        HistoryIndexAddOneProc(&SOEOrder, SOE_MAXNUM);  
                       
        soebuf->PReadEEP++;
	    soebuf->PReadEEP %= MaxSOEBuf;	
        
	    i++;
		if(i>=5)
        {
			break;
        }
	}
    
	if(flag == 1)
	{	
		SaveHistoryDataIndex(EEP_SOERecordIndex, SOEOrder);	
	}
}



/**********************************************************************
//函数名称： ClearSOERecord
//函数功能： 清零SOE记录
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ClearSOERecord(void)
{
    HistoryIndexStruct index = {0, 0};
    
    SaveHistoryDataIndex(EEP_SOERecordIndex, index);
}


/**********************************************************************
//函数名称： GetSOERecordNumber
//函数功能： 读取SOE总条数
//输入参数： 
//输出参数： 
//返回值：条数
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 GetSOERecordNumber(void)
{
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_SOERecordIndex);
    
    return index.ReportAll;
}


/**********************************************************************
//函数名称： GetSOERecord
//函数功能： 读取SOE记录
//输入参数： num:第N条(1-N),  buf：记录结构体
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetSOERecord(Uint16 num, SOERecordStruct *buf)
{
    Uint16 order = 0;
    Uint32 eepaddr = 0;
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_SOERecordIndex);
    
    if(num > index.ReportAll) //无记录
    {
        memset(buf, 0, SOERECORD_LENGTH);
    }
    else
    {
        if(index.ReportAll == SOE_MAXNUM)
        {
            order = (index.CurrentRead + num - 1) % SOE_MAXNUM;            
        }
        else
        {
            order = num - 1;
        }
        
        eepaddr = order * SOERECORD_LENGTH + EEP_SOERecordData;
        Eeprom_ReadData(eepaddr, (Uint8 *)buf, SOERECORD_LENGTH);    
    }
}



/**********************************************************************
//函数名称： SaveYKRecord
//函数功能： 保存遥控记录
//输入参数： buf:记录
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveYKRecord(YKCmdRecordBufStruct *buf)
{
    Uint8 i=0,flag=0;	
    HistoryIndexStruct index = {0};
    Uint32 eepaddr = 0;	
    Uint8 readflag = 0;
      
    while(buf->PRead != buf->PWrite)
	{  
        if(readflag == 0)
        {
            readflag = 1;
             index = GetHistoryDataIndex(EEP_YKRecordIndex);
        }
        
        flag=1;	        
        eepaddr = index.CurrentRead * YKRECORD_LENGTH + EEP_YKRecordData;
        Eeprom_WriteData(eepaddr, (Uint8 *)&buf->YKRecordBuf[buf->PRead], YKRECORD_LENGTH);                
        HistoryIndexAddOneProc(&index, YKRECORD_MAXNUM);  
                       
        buf->PRead++;
	    buf->PRead %= EVENTRECORDBUFNUM;	
        
	    i++;
		if(i>=5)
        {
			break;
        }
	}
    
	if(flag == 1)
	{	
		SaveHistoryDataIndex(EEP_YKRecordIndex, index);	
	}
}


/**********************************************************************
//函数名称： ClearYKRecord
//函数功能： 清除记录
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ClearYKRecord(void)
{
    HistoryIndexStruct index = {0, 0};
    
    SaveHistoryDataIndex(EEP_YKRecordIndex, index);
}


/**********************************************************************
//函数名称： GetYKRecordNumber
//函数功能： 读取记录总条数
//输入参数： 
//输出参数： 
//返回值：条数
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 GetYKRecordNumber(void)
{
    HistoryIndexStruct index = {0};

    index = GetHistoryDataIndex(EEP_YKRecordIndex);
    
    return index.ReportAll;
}


/**********************************************************************
//函数名称： GetYKRecord
//函数功能： 读取遥控记录
//输入参数： num:第N条(1-N),  buf：记录结构体
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetYKRecord(Uint16 num, YKRecordStruct *buf)
{
    Uint16 order = 0;
    Uint32 eepaddr = 0;
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_YKRecordIndex);
    
    if(num > index.ReportAll) //无记录
    {
        memset(buf, 0, HOURFREEZE_LENGTH);
    }
    else
    {
        if(index.ReportAll == YKRECORD_MAXNUM)
        {
            order = (index.CurrentRead + num - 1) % YKRECORD_MAXNUM;            
        }
        else
        {
            order = num - 1;
        }
        
        eepaddr = order * YKRECORD_LENGTH + EEP_YKRecordData;
        Eeprom_ReadData(eepaddr, (Uint8 *)buf, YKRECORD_LENGTH);    
    }

}



/**********************************************************************
//函数名称： SaveEventRecord
//函数功能： 保存事件记录
//输入参数： buf:记录BUF
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveEventRecord(EventRecordBufStruct *buf)
{
    Uint8 i=0,flag=0;	
    HistoryIndexStruct index = {0};
    Uint32 eepaddr = 0;	
    Uint8 readflag = 0;
      
    while(buf->PReadEEP != buf->PWrite)
	{   
        if(readflag == 0)
        {
            readflag = 1;
            index = GetHistoryDataIndex(EEP_EventRecordIndex);
        }
        
        flag=1;	        
        eepaddr = index.CurrentRead * EVENTRECORD_LENGTH + EEP_EventRecordData;
        Eeprom_WriteData(eepaddr, (Uint8 *)&buf->Buf[buf->PReadEEP], EVENTRECORD_LENGTH);                
        HistoryIndexAddOneProc(&index, EVENTRECORD_MAXNUM);  
                       
        buf->PReadEEP++;
	    buf->PReadEEP %= EVENTRECORDBUFNUM;	
        
	    i++;
		if(i>=5)
        {
			break;
        }
	}
    
	if(flag == 1)
	{	
		SaveHistoryDataIndex(EEP_EventRecordIndex, index);	
	}
}


/**********************************************************************
//函数名称： ClearEventRecord
//函数功能： 清除记录
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ClearEventRecord(void)
{
    HistoryIndexStruct index = {0, 0};
    
    SaveHistoryDataIndex(EEP_EventRecordIndex, index);
}


/**********************************************************************
//函数名称： GetEventRecordNumber
//函数功能： 读取记录总条数
//输入参数： 
//输出参数： 
//返回值：条数
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 GetEventRecordNumber(void)
{
   HistoryIndexStruct index = {0};
   
   index = GetHistoryDataIndex(EEP_EventRecordIndex);

    return index.ReportAll;
}


/**********************************************************************
//函数名称： GetEventRecord
//函数功能： 读取事件记录
//输入参数： num:第N条(1-N),  buf：记录结构体
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetEventRecord(Uint16 num, EventRecordStruct *buf)
{
    Uint16 order = 0;
    Uint32 eepaddr = 0;
    HistoryIndexStruct index = {0};
    
    index = GetHistoryDataIndex(EEP_EventRecordIndex);
    
    if(num > index.ReportAll) //无记录
    {
        memset(buf, 0, HOURFREEZE_LENGTH);
    }
    else
    {
        if(index.ReportAll == EVENTRECORD_MAXNUM)
        {
            order = (index.CurrentRead + num - 1) % EVENTRECORD_MAXNUM;            
        }
        else
        {
            order = num - 1;
        }
        
        eepaddr = order * EVENTRECORD_LENGTH + EEP_EventRecordData;
        Eeprom_ReadData(eepaddr, (Uint8 *)buf, EVENTRECORD_LENGTH);    
    }
}






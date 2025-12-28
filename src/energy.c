#include <math.h>
#include "energy.h"
#include "parameter.h"
#include "instantaneous.h"
#include "bsp.h"
#include "at24cxx.h"
#include "publiclib.h"



//************************************************************//
//全局变量定义
//************************************************************//
EnergyStructType g_EnergyData_ws; //电能
EnergyTimeCountStruct g_EnergyTime; //时间计时



/**********************************************************************
//函数名称： UpdateBackupEnergyData
//函数功能： 更新备份寄存器的电量数据
//输入参数： energy:电能
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void UpdateBackupEnergyData(EnergyStructType energy)
{
    Uint16 *energypoint;
    energypoint = (Uint16 *)&energy;
    
    for(Uint8 n = 0; n < (sizeof(EnergyStructType) / 2); n++)
    {
        WriteBackupReg(n, energypoint[n]);
    }
}


/**********************************************************************
//函数名称： ReadBackupEnergyData
//函数功能： 读取备份寄存器的电量数据
//输入参数： 
//输出参数： 
//返回值：电能
//开发者及日期：
//更改记录： 
**********************************************************************/
EnergyStructType ReadBackupEnergyData(void)
{
    EnergyStructType energy;
    Uint16 *energypoint;
    energypoint = (Uint16 *)&energy;
    
    for(Uint8 n = 0; n < (sizeof(EnergyStructType) / 2); n++)
    {
        energypoint[n] = ReadBackupReg(n);
    } 
    
    return energy;    
}


/**********************************************************************
//函数名称： CalculateEnergyFromPower
//函数功能： 通过功率计算一个时间段的电能,按照功率乘以时间来计算电能
//输入参数： powervalue:功率， xms:时间长度
//输出参数： 
//返回值：energyvalue:电能
//开发者及日期：
//更改记录： 
**********************************************************************/
float CalculateEnergyFromPower(float powervalue, Uint32 xms)
{
    float energyvalue = 0;
    
    energyvalue = powervalue * xms * 0.001;
    
    return energyvalue;
}


/**********************************************************************
//函数名称： CalculateEnergyProcess
//函数功能： 计算电量处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void CalculateEnergyProcess(void)
{
    FloatAllYcUnionType tempyc;
    float value = 0;
    
    tempyc = GetInstantaneousData();
    
    //有功电能计算
    value = CalculateEnergyFromPower(tempyc.Item.Pa, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_PEnergyA += value;
    }
    else
    {
        g_EnergyData_ws.FX_PEnergyA += value;
    }
    
    value = CalculateEnergyFromPower(tempyc.Item.Pb, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_PEnergyB += value;
    }
    else
    {
        g_EnergyData_ws.FX_PEnergyB += value;
    }
    
    value = CalculateEnergyFromPower(tempyc.Item.Pc, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_PEnergyC += value;
    }
    else
    {
        g_EnergyData_ws.FX_PEnergyC += value;
    }
    
    g_EnergyData_ws.ZX_PEnergySum = g_EnergyData_ws.ZX_PEnergyA + g_EnergyData_ws.ZX_PEnergyB + g_EnergyData_ws.ZX_PEnergyC;
    g_EnergyData_ws.FX_PEnergySum = g_EnergyData_ws.FX_PEnergyA + g_EnergyData_ws.FX_PEnergyB + g_EnergyData_ws.FX_PEnergyC;
       
    //无功电能计算
    value = CalculateEnergyFromPower(tempyc.Item.Qa, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_QEnergyA += value;
    }
    else
    {
        g_EnergyData_ws.FX_QEnergyA += value;
    }
    
    value = CalculateEnergyFromPower(tempyc.Item.Qb, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_QEnergyB += value;
    }
    else
    {
        g_EnergyData_ws.FX_QEnergyB += value;
    }
    
    value = CalculateEnergyFromPower(tempyc.Item.Qc, ENERGY_INTERVAL);
    if(value >= 0)
    {
        g_EnergyData_ws.ZX_QEnergyC += value;
    }
    else
    {
        g_EnergyData_ws.FX_QEnergyC += value;
    }
    
    g_EnergyData_ws.ZX_QEnergySum = g_EnergyData_ws.ZX_QEnergyA + g_EnergyData_ws.ZX_QEnergyB + g_EnergyData_ws.ZX_QEnergyC;
    g_EnergyData_ws.FX_QEnergySum = g_EnergyData_ws.FX_QEnergyA + g_EnergyData_ws.FX_QEnergyB + g_EnergyData_ws.FX_QEnergyC;

    //计算CRC    
    g_EnergyData_ws.DataCRC = CalCDataCRC16((Uint8*)&g_EnergyData_ws, (sizeof(EnergyStructType) - DATACRCLENGTH));
    
    //更新备份电量数据
    UpdateBackupEnergyData(g_EnergyData_ws);    
}


/**********************************************************************
//函数名称： SaveEnergyDataToMemory
//函数功能： 保存电量到存储器
//输入参数： energy:电量
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveEnergyDataToMemory(EnergyStructType energy)
{
    Eeprom_WriteData(EEP_EnergyData, (Uint8 *)&energy, sizeof(EnergyStructType));
}


/**********************************************************************
//函数名称： ReadEnergyDataFromMemory
//函数功能： 读取电量
//输入参数： 
//输出参数： 
//返回值：电量
//开发者及日期：
//更改记录： 
**********************************************************************/
EnergyStructType ReadEnergyDataFromMemory(void)
{
    EnergyStructType tempenergy;
    
    Eeprom_ReadData(EEP_EnergyData, (Uint8 *)&tempenergy, sizeof(EnergyStructType));
    
    return tempenergy;
}


/**********************************************************************
//函数名称： SaveEnergyDataProc
//函数功能： 保存电量处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SaveEnergyDataProc(void)
{
    if(g_EnergyTime.EnergySaveDelay_sec > ENERGY_SAVEINTERVAL)
    {
        g_EnergyTime.EnergySaveDelay_sec = 0;            
        SaveEnergyDataToMemory(g_EnergyData_ws);
    } 
}


/**********************************************************************
//函数名称： PowerOnEnergyInit
//函数功能： 上电电量数据初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void PowerOnEnergyInit(void)
{
    Uint32 valuecrc = 0x5A5A5A5A;
    EnergyStructType tempenergy;
    
    //读取备份寄存器电量    
    tempenergy = ReadBackupEnergyData();
    
    //计算CRC
    valuecrc = CalCDataCRC16((Uint8*)&tempenergy, (sizeof(EnergyStructType) - DATACRCLENGTH));    
    
    if(valuecrc == tempenergy.DataCRC)
    {
        g_EnergyData_ws = tempenergy;             
    }
    else  //备份寄存器中的数据CRC错误，从存储器中读取数据
    {
        for(Uint8 n = 0; n < 3; n++)
        {
            tempenergy = ReadEnergyDataFromMemory();
            valuecrc = CalCDataCRC16((Uint8*)&tempenergy, (sizeof(EnergyStructType) - DATACRCLENGTH));
            if(valuecrc == tempenergy.DataCRC)
            {
                g_EnergyData_ws = tempenergy;
                break;
            }            
        }   
    }
}


/**********************************************************************
//函数名称： ClearAllEnergy
//函数功能： 清零所有电量
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ClearAllEnergy(void)
{ 
    memset((Uint8 *)&g_EnergyData_ws, 0, sizeof(EnergyStructType));
    g_EnergyData_ws.DataCRC = CalCDataCRC16((Uint8*)&g_EnergyData_ws, (sizeof(EnergyStructType) - DATACRCLENGTH)); 
    
    UpdateBackupEnergyData(g_EnergyData_ws);    
    SaveEnergyDataToMemory(g_EnergyData_ws);
}


/**********************************************************************
//函数名称： GetEnergyDataKwh100
//函数功能： 获取电量，单位是Kwh，换算0.01
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void GetEnergyDataKwh100(EnergyStuctUint32 *energy)
{
    float ratio = 36000.0f;
    
    energy->ZX_PEnergySum = g_EnergyData_ws.ZX_PEnergySum / ratio;
    energy->ZX_PEnergyA = g_EnergyData_ws.ZX_PEnergyA / ratio;
    energy->ZX_PEnergyB = g_EnergyData_ws.ZX_PEnergyB / ratio;
    energy->ZX_PEnergyC = g_EnergyData_ws.ZX_PEnergyC / ratio;    
    
    energy->ZX_QEnergySum = g_EnergyData_ws.ZX_QEnergySum / ratio;
    energy->ZX_QEnergyA = g_EnergyData_ws.ZX_QEnergyA / ratio;
    energy->ZX_QEnergyB = g_EnergyData_ws.ZX_QEnergyB / ratio;
    energy->ZX_QEnergyC = g_EnergyData_ws.ZX_QEnergyC / ratio;
    
    energy->FX_PEnergySum = fabs(g_EnergyData_ws.FX_PEnergySum / ratio);
    energy->FX_PEnergyA = fabs(g_EnergyData_ws.FX_PEnergyA / ratio);
    energy->FX_PEnergyB = fabs(g_EnergyData_ws.FX_PEnergyB / ratio);
    energy->FX_PEnergyC = fabs(g_EnergyData_ws.FX_PEnergyC / ratio);
    
    energy->FX_QEnergySum = fabs(g_EnergyData_ws.FX_QEnergySum / ratio);
    energy->FX_QEnergyA = fabs(g_EnergyData_ws.FX_QEnergyA / ratio);
    energy->FX_QEnergyB = fabs(g_EnergyData_ws.FX_QEnergyB / ratio);
    energy->FX_QEnergyC = fabs(g_EnergyData_ws.FX_QEnergyC / ratio);  
}




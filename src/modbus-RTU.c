#include "modbus-RTU.h"
#include "parameter.h"
#include "ykhandle.h"
#include "yxhandle.h"
#include "rtc.h"
#include "instantaneous.h"
#include "energy.h"
#include "historydata.h"
#include "protect.h"
#include "autocalibrate.h"



//************************************************************//
//外部全局变量
//************************************************************//
extern YKCmdFlagStruct g_YKCmdFlag;
extern AllYXUnion g_RunYX, g_FinalYX;
extern RegSOEStructType g_RegSOE;
extern FloatAllYcUnionType  FloatAllYcVal2;

extern const ParaRangeStruct ParaRangeList[]; //参数范围数组
extern const ParaRangeStruct FactoryParaRangeList[]; //厂内参数范围数据
extern AllParamterStruct g_AllParameter; //所有参数
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志
extern Uint8 g_SoftVersion[SOFTVERLEN];
extern Uint8 g_RS485PrintFlag;
extern AutoCalibrateStruct g_AutoCalibrate;



//************************************************************//
//全局变量定义
//************************************************************//
Uint8 g_FactoryMode; //调试模式:  TRUE-调试模式, FALSE-运行模式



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
//函数名称： Modbus_CRC16
//函数功能： 计算CRC
//输入参数： pBuf：数据BUF， Count：数据个数
//输出参数： 
//返回值：CRC
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_CRC16(const Uint8 * const pBuf, const Uint8 Count)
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
//函数名称： Modbus_GetData_Uint16
//函数功能： 从BUF获取Uint16
//输入参数： pDest：数据BUF
//输出参数： 
//返回值：Uint16
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetData_Uint16(Uint8 *pDest)
{
	return(*pDest * 256 + *(pDest + 1));
}


/**********************************************************************
//函数名称： Modbus_PutData_Uint16
//函数功能： 把Uint16填入BUF
//输入参数： Data：CRC，   pDest：BUF
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_PutData_Uint16(const Uint16 Data, Uint8 * const pDest)
{
	*(pDest + 0) = Data >> 8;
	*(pDest + 1) = Data & 0xff;
}


/**********************************************************************
//函数名称： Modbus_FillUpCRCToBuf
//函数功能： BUF填充CRC数据，并处理数据长度
//输入参数： buf：数据BUF， buflen：数据长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_FillUpCRCToBuf(Uint8 *buf, Uint32 *buflen)
{
    Uint16 crc = 0;
    
    crc = Modbus_CRC16(buf, *buflen);
    Modbus_PutData_Uint16(crc, &buf[*buflen]);
    
    *buflen += 2;
}



/**********************************************************************
//函数名称： Modbus_IsRegAddrValid
//函数功能： 寄存器地址是否有效
//输入参数： function：功能码，见定义FunctionList， regaddr：寄存器地址， regcount：寄存器个数， 
//输出参数： 
//返回值：FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_IsRegAddrValid(Uint8 function, Uint16 regaddr, Uint8 regcount)
{
    Uint8 ret = FALSE;
    Uint16 maxaddr = 0;
    
    maxaddr = regaddr + regcount - 1;
    
    switch(function)
    {
        case FUNC_03H:
        {
            if((regaddr >= REGADDR_TIME_MIN) && (maxaddr <= REGADDR_TIME_MAX)) //时间
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_VERSIONINFO_MIN) && (maxaddr <= REGADDR_VERSIONINFO_MAX)) //版本信息
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_PARA_MIN) && (maxaddr <= REGADDR_PARA_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_YXYC_MIN) && (maxaddr <= REGADDR_YXYC_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_SOE_MIN) && (maxaddr <= REGADDR_SOE_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_YKRECORD_MIN) && (maxaddr <= REGADDR_YKRECORD_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_EVENTRECORD_MIN) && (maxaddr <= REGADDR_EVENTRECORD_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_HOURFREEZE_MIN) && (maxaddr <= REGADDR_HOURFREEZE_MAX))
            {
                ret = TRUE;
            }
            else if((g_FactoryMode == TRUE) && (regaddr >= REGADDR_FACTORYPARA_MIN) && (maxaddr <= REGADDR_FACTORYPARA_MAX))
            {
                ret = TRUE;
            }
            else
            {
                ret = FALSE;
            }               
            break;
        }
        case FUNC_05H:  //05功能码时，只有一个寄存器
        {
            if((regaddr >= REGADDR_YKCMD_MIN) && (regaddr <= REGADDR_YKCMD_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr == REGADDR_FACTORYYKCMD_FACTORYMODE) 
                    || ((g_FactoryMode == TRUE) && (regaddr >= REGADDR_FACTORYYKCMD_MIN) && (regaddr <= REGADDR_FACTORYYKCMD_MAX)))
            {
                ret = TRUE;
            }
            else
            {
                ret = FALSE;
            } 
            break;
        }
        case FUNC_10H:
        {
            if((regaddr >= REGADDR_TIME_MIN) && (maxaddr <= REGADDR_TIME_MAX))
            {
                ret = TRUE;
            }
            else if((regaddr >= REGADDR_PARA_MIN) && (maxaddr <= REGADDR_PARA_MAX))
            {
                ret = TRUE;
            }
            else if((g_FactoryMode == TRUE) && (regaddr >= REGADDR_FACTORYPARA_MIN) && (maxaddr <= REGADDR_FACTORYPARA_MAX))
            {
                ret = TRUE;
            }
            else
            {
                ret = FALSE;
            } 
            break;
        }
        default:
        {
            ret = FALSE;
            break;
        }
    }
    
    return ret;
}


/**********************************************************************
//函数名称： Modbus_GetSOERecordRegData
//函数功能： 获取记录的一个寄存器数据
//输入参数： regaddr：寄存器地址, buf:记录BUF
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetSOERecordRegData(Uint16 regaddr, SOERecordStruct buf)
{
    Uint16 data = 0;
    
    switch(regaddr)
    {
        case 0:
        {
            data = (buf.Number << 8) | buf.State;
            break;
        }
        case 1:
        {
            data = (buf.Year << 8) | buf.Month;
            break;
        }
        case 2:
        {
            data = (buf.Day << 8) | buf.Hour;
            break;
        }
        case 3:
        {
            data = (buf.Minute << 8) | buf.Second;
            break;
        }
        case 4:
        {
            data = buf.Msecond;
            break;
        }
        default:
            break;
    }
    
    return data;
}


/**********************************************************************
//函数名称： Modbus_GetHourFreezeRegData
//函数功能： 获取记录的一个寄存器数据
//输入参数： regaddr：寄存器地址, buf:记录BUF
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetHourFreezeRegData(Uint16 regaddr, HourFreezeStruct buf)
{
    Uint16 data = 0;
    
    switch(regaddr)
    {
        case 0:
        {
            data = (buf.Year << 8) | buf.Month;
            break;
        }
        case 1:
        {
            data = (buf.Day << 8) | buf.Hour;
            break;
        }
        case 2:
        {
            data = (buf.Minute << 8) | buf.Second;
            break;
        }
        case 3:
        {
            data = buf.Msecond;
            break;
        }
        case 4:
        {
            data = buf.ZX_PEnergySum >> 16;
            break;
        }
        case 5:
        {
            data = buf.ZX_PEnergySum;
            break;
        }
        case 6:
        {
            data = buf.ZX_PEnergyA >> 16;
            break;
        }
        case 7:
        {
            data = buf.ZX_PEnergyA;
            break;
        }
        case 8:
        {
            data = buf.ZX_PEnergyB >> 16;
            break;
        }
        case 9:
        {
            data = buf.ZX_PEnergyB;
            break;
        }
        case 10:
        {
            data = buf.ZX_PEnergyC >> 16;
            break;
        }
        case 11:
        {
            data = buf.ZX_PEnergyC;
            break;
        }
        case 12:
        {
            data = buf.FX_PEnergySum >> 16;
            break;
        }
        case 13:
        {
            data = buf.FX_PEnergySum;
            break;
        }
        case 14:
        {
            data = buf.FX_PEnergyA >> 16;
            break;
        }
        case 15:
        {
            data = buf.FX_PEnergyA;
            break;
        }
        case 16:
        {
            data = buf.FX_PEnergyB >> 16;
            break;
        }
        case 17:
        {
            data = buf.FX_PEnergyB;
            break;
        }
        case 18:
        {
            data = buf.FX_PEnergyC >> 16;
            break;
        }
        case 19:
        {
            data = buf.FX_PEnergyC;
            break;
        }
        default:
            break;    
    }

    return data;
}


/**********************************************************************
//函数名称： Modbus_GetYKRecordRegData
//函数功能： 获取记录的一个寄存器数据
//输入参数： regaddr：寄存器地址, buf:记录BUF
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetYKRecordRegData(Uint16 regaddr, YKRecordStruct buf)
{
    Uint16 data = 0;
    
    switch(regaddr)
    {
        case 0:
        {
            data = (buf.Year << 8) | buf.Month;
            break;
        }
        case 1:
        {
            data = (buf.Day << 8) | buf.Hour;
            break;
        }
        case 2:
        {
            data = (buf.Minute << 8) | buf.Second;
            break;
        }
        case 3:
        {
            data = buf.Msecond;
            break;
        }
        case 4:
        {
            data = buf.YKCmd;
            break;
        }
        case 5:
        {
            data = buf.YKCmdData;
            break;
        }
        default:
            break;    
    }

    return data;
}



/**********************************************************************
//函数名称： Modbus_GetEventRecordRegData
//函数功能： 获取记录的一个寄存器数据
//输入参数： regaddr：寄存器地址, buf:记录BUF
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetEventRecordRegData(Uint16 regaddr, EventRecordStruct buf)
{
    Uint16 data = 0;
    
    switch(regaddr)
    {
        case 0:
        {
            data = (buf.Year << 8) | buf.Month;
            break;
        }
        case 1:
        {
            data = (buf.Day << 8) | buf.Hour;
            break;
        }
        case 2:
        {
            data = (buf.Minute << 8) | buf.Second;
            break;
        }
        case 3:
        {
            data = buf.Msecond;
            break;
        }
        case 4:
        {
            data = buf.ProtectType;
            break;
        }
        case 5:
        {
            data = buf.Ua;
            break;
        }
        case 6:
        {
            data = buf.Ub;
            break;
        }
        case 7:
        {
            data = buf.Uc;
            break;
        }
        case 8:
        {
            data = buf.Ia;
            break;
        }
        case 9:
        {
            data = buf.Ib;
            break;
        }
        case 10:
        {
            data = buf.Ic;
            break;
        }
        default:
            break;    
    }

    return data;
}


/**********************************************************************
//函数名称： Modbus_GetRTCRegData
//函数功能： 读取RTC的一个寄存器数据
//输入参数： regaddr：寄存器地址, temptime:时间BUF
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetRTCRegData(Uint16 regaddr, TimeStructType temptime)
{
    Uint16 data = 0;
    
    switch(regaddr - REGADDR_TIME_MIN)
    {
        case 0:
        {
            data = (temptime.Year << 8) | temptime.Month;
            break;
        }
        case 1:
        {
            data = (temptime.Day << 8) | temptime.Hour;
            break;
        }
        case 2:
        {
            data = (temptime.Minute << 8) | temptime.Second;
            break;
        }
        case 3:
        {
            data = temptime.Msecond;
            break;
        }
        default:
            break;
    }    
    
    return data;
}


/**********************************************************************
//函数名称： Modbus_GetVersionInfoRegData
//函数功能： 读取版本信息的一个寄存器数据
//输入参数： regaddr：寄存器地址
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetVersionInfoRegData(Uint16 regaddr)
{
    Uint16 regdata = 0;
    Uint16 addr = 0;
    
    addr = regaddr - REGADDR_VERSIONINFO_MIN;
    regdata = g_SoftVersion[addr];

    return regdata;
}


/**********************************************************************
//函数名称： Modbus_GetParameterRegData
//函数功能： 读取参数的一个寄存器数据
//输入参数： regaddr：寄存器地址
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetParameterRegData(Uint16 regaddr)
{
    Uint16 regdata = 0;
    
    switch(regaddr)
    {
        case REGADDR_PARA_LORAPARA: 
        {
            regdata = g_AllParameter.CommonPara.LoraAddr;
            break;
        }
        case REGADDR_PARA_LORAPARA + 1:
        {
            regdata = g_AllParameter.CommonPara.LoraChannel;
            break;
        }
        case REGADDR_PARA_LORAPARA + 2:
        {
            regdata = g_AllParameter.CommonPara.LoraDstAddr;
            break;
        }
        case REGADDR_PARA_LORAPARA + 3:
        {
            regdata = g_AllParameter.CommonPara.LoraDstChannel;
            break;
        }
        case REGADDR_PARA_DEVICEADDR:
        {
            regdata = g_AllParameter.CommonPara.DeviceAddr;
            break;
        }                
        case REGADDR_PARA_CT:
        {
            regdata = g_AllParameter.CommonPara.CTPrimary;
            break;
        }
        case REGADDR_PARA_DOPULSEWIDTH:
        {
            regdata = g_AllParameter.CommonPara.DOPulseWidth;
            break;
        }
        case REGADDR_PARA_CT_SECOND:
        {
            regdata = g_AllParameter.CommonPara.CTSecond;
            break;
        }
        case REGADDR_PARA_DI:
        {
            regdata = g_AllParameter.CommonPara.DI1InitState;
            break;
        }        
        case REGADDR_PARA_DI + 1:
        {
            regdata = g_AllParameter.CommonPara.DI1Config;
            break;
        }
        case REGADDR_PARA_DI + 2:
        {
            regdata = g_AllParameter.CommonPara.DI2InitState;
            break;
        }
        case REGADDR_PARA_DI + 3:
        {
            regdata = g_AllParameter.CommonPara.DI2Config;
            break;
        }
        case REGADDR_PARA_PROTECT_OVERVOLTAGE:
        {
            regdata = g_AllParameter.ProtectPara.OverVoltage_Switch;
            break;
        }
        case REGADDR_PARA_PROTECT_OVERVOLTAGE + 1: 
        {
            regdata = g_AllParameter.ProtectPara.OverVoltage_Value;
            break;
        }
        case REGADDR_PARA_PROTECT_OVERVOLTAGE + 2: 
        {
            regdata = g_AllParameter.ProtectPara.OverVoltage_Delay;
            break;
        }
        case REGADDR_PARA_PROTECT_LOWVOLTAGE: 
        {
            regdata = g_AllParameter.ProtectPara.LowVoltage_Switch;
            break;
        }
        case REGADDR_PARA_PROTECT_LOWVOLTAGE + 1: 
        {
            regdata = g_AllParameter.ProtectPara.LowVoltage_Value;
            break;
        }
        case REGADDR_PARA_PROTECT_LOWVOLTAGE + 2: 
        {
            regdata = g_AllParameter.ProtectPara.LowVoltage_Delay;
            break;
        }
        case REGADDR_PARA_PROTECT_BREAKPHASE: 
        {
            regdata = g_AllParameter.ProtectPara.BreakPhase_Switch;
            break;
        }
        case REGADDR_PARA_PROTECT_BREAKPHASE + 1: 
        {
            regdata = g_AllParameter.ProtectPara.BreakPhase_Value;
            break;
        }
        case REGADDR_PARA_PROTECT_BREAKPHASE + 2: 
        {
            regdata = g_AllParameter.ProtectPara.BreakPhase_Delay;
            break;
        }
        default:
            break;
    }
    
    return regdata;
}


/**********************************************************************
//函数名称： Modbus_GetFactoryParaRegData
//函数功能： 读取厂内参数的一个寄存器数据
//输入参数： regaddr：寄存器地址
//输出参数： 
//返回值：data:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetFactoryParaRegData(Uint16 regaddr)
{
    Uint16 regdata = 0;
    
    switch(regaddr)
    {
        //通道系数
        case REGADDR_FACTORYPARA_COEFF:
        {
            regdata = g_AllParameter.CoeffPara.CoeffUa;
            break;
        }
        case REGADDR_FACTORYPARA_COEFF + 1:
        {
            regdata = g_AllParameter.CoeffPara.CoeffUb;
            break;
        }
        case REGADDR_FACTORYPARA_COEFF + 2:
        {
            regdata = g_AllParameter.CoeffPara.CoeffUc;
            break;
        }
        case REGADDR_FACTORYPARA_COEFF + 3:
        {
            regdata = g_AllParameter.CoeffPara.CoeffIa;
            break;
        }
        case REGADDR_FACTORYPARA_COEFF + 4:
        {
            regdata = g_AllParameter.CoeffPara.CoeffIb;
            break;
        }
        case REGADDR_FACTORYPARA_COEFF + 5:
        {
            regdata = g_AllParameter.CoeffPara.CoeffIc;
            break;
        }
        case REGADDR_PARA_UMAX:
        {
            regdata = g_AllParameter.CoeffPara.UMaxValue;
            break;
        }
        case REGADDR_PARA_IMAX:
        {
            regdata = g_AllParameter.CoeffPara.IMaxValue;
            break;
        }
        default:
            break;
    }
    
    return regdata;
}


/**********************************************************************
//函数名称： Modbus_GetPEnergyOneRegData
//函数功能： 读取有功电能的一个寄存器数据
//输入参数： opaddr：寄存器地址   tempenergy:电量数据
//输出参数： 
//返回值：regdata:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetPEnergyOneRegData(Uint16 opaddr, EnergyStuctUint32 tempenergy)
{
    Uint16 regdata = 0;
    
    switch(opaddr - REGADDR_YXYC_ENERGY_P)
    {
        case 0:
        {
            regdata = tempenergy.ZX_PEnergySum >> 16;                        
            break;                        
        }
        case 1:
        {
            regdata = tempenergy.ZX_PEnergySum;                        
            break;                        
        }   
        case 2:
        {
            regdata = tempenergy.ZX_PEnergyA >> 16;
            break;
        }
        case 3:
        {
            regdata = tempenergy.ZX_PEnergyA;
            break;
        }
        case 4:
        {
            regdata = tempenergy.ZX_PEnergyB >> 16;
            break;
        }  
        case 5:
        {
            regdata = tempenergy.ZX_PEnergyB;
            break;
        }
        case 6:
        {
            regdata = tempenergy.ZX_PEnergyC >> 16;
            break;
        }
        case 7:
        {
            regdata = tempenergy.ZX_PEnergyC;
            break;
        }
        case 8:
        {
            regdata = tempenergy.FX_PEnergySum >> 16;
            break;
        }
        case 9:
        {
            regdata = tempenergy.FX_PEnergySum;
            break;
        }
        case 10:
        {
            regdata = tempenergy.FX_PEnergyA >> 16;
            break;
        } 
        case 11:
        {
            regdata = tempenergy.FX_PEnergyA;
            break;
        }  
        case 12:
        {
            regdata = tempenergy.FX_PEnergyB >> 16;
            break;
        } 
        case 13:
        {
            regdata = tempenergy.FX_PEnergyB;
            break;
        }
        case 14:
        {
            regdata = tempenergy.FX_PEnergyC >> 16;
            break;
        } 
        case 15:
        {
            regdata = tempenergy.FX_PEnergyC;
            break;
        }
        default:
            break;                        
    } 
    
    return regdata;
}


/**********************************************************************
//函数名称： Modbus_GetQEnergyOneRegData
//函数功能： 读取无功电能的一个寄存器数据
//输入参数： opaddr：寄存器地址   tempenergy:电量数据
//输出参数： 
//返回值：regdata:数据
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 Modbus_GetQEnergyOneRegData(Uint16 opaddr, EnergyStuctUint32 tempenergy)
{
    Uint16 regdata = 0;
    
    switch(opaddr - REGADDR_YXYC_ENERGY_Q)
    {
        case 0:
        {
            regdata = tempenergy.ZX_QEnergySum >> 16;
            break;
        }
        case 1:
        {
            regdata = tempenergy.ZX_QEnergySum;
            break;
        }
        case 2:
        {
            regdata = tempenergy.ZX_QEnergyA >> 16;
            break;
        }
        case 3:
        {
            regdata = tempenergy.ZX_QEnergyA;
            break;
        }
        case 4:
        {
            regdata = tempenergy.ZX_QEnergyB >> 16;
            break;
        }
        case 5:
        {
            regdata = tempenergy.ZX_QEnergyB;
            break;
        }
        case 6:
        {
            regdata = tempenergy.ZX_QEnergyC >> 16;
            break;
        }
        case 7:
        {
            regdata = tempenergy.ZX_QEnergyC;
            break;
        }
        case 8:
        {
            regdata = tempenergy.FX_QEnergySum >> 16;
            break;
        }
        case 9:
        {
            regdata = tempenergy.FX_QEnergySum;
            break;
        }
        case 10:
        {
            regdata = tempenergy.FX_QEnergyA >> 16;
            break;
        }
        case 11:
        {
            regdata = tempenergy.FX_QEnergyA;
            break;
        }
        case 12:
        {
            regdata = tempenergy.FX_QEnergyB >> 16;
            break;
        }
        case 13:
        {
            regdata = tempenergy.FX_QEnergyB;
            break;
        }
        case 14:
        {
            regdata = tempenergy.FX_QEnergyC >> 16;
            break;
        }
        case 15:
        {
            regdata = tempenergy.FX_QEnergyC;
            break;
        }
        default:
            break;
    }

    return regdata;
}


/**********************************************************************
//函数名称： Modbus_Func03HFillUpRegData
//函数功能： 填充寄存器数据
//输入参数： regaddr：寄存器地址， regcount：寄存器个数 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Func03HFillUpRegData(Uint16 regaddr, Uint16 regcount, Uint8 *responsebuf, Uint32 *responselen)
{
    Uint16 opaddr = 0;
    Uint16 regdata = 0;
    int32 value32s = 0;
    int16 value16s = 0;
    Uint16 recordnum = 0;
    Uint16 recordreg = 0; 
    TimeStructType temptime = {0};
    EnergyStuctUint32 tempenergy = {0};
    SOERecordStruct tempsoe = {0};
    HourFreezeStruct temphourfreeze = {0};
    YKRecordStruct tempykrecord = {0};
    EventRecordStruct tempeventrecord = {0};
    
    Uint8 flagnum = 0; //标志数组的序号
    Uint8 flagbit = 0; //标志的位
    Uint8 flag_time = FALSE;
    Uint8 flag_energy = FALSE;
    Uint8 flag_currentsoe = FALSE; //当前SOE
    Uint32 flag_soe[SOE_MAXCOUNT / 32 + 1] ={0}; 
    Uint32 flag_hourfreeze[HOURFREEZE_MAXCOUNT / 32 + 1] ={0};
    Uint32 flag_ykrecord[YKRECORD_MAXCOUNT / 32 + 1] = {0};
    Uint32 flag_eventrecord[EVENTRECORD_MAXCOUNT /32 + 1] = {0};    
    
    memset(flag_soe, 0, sizeof(flag_soe));
    memset(flag_hourfreeze, 0, sizeof(flag_hourfreeze));
    memset(flag_ykrecord, 0, sizeof(flag_ykrecord));
    memset(flag_eventrecord, 0, sizeof(flag_eventrecord));
    
    for(Uint16 n = 0; n < regcount; n++)
    {
        opaddr = regaddr + n;
        regdata = 0;       
        
        if((opaddr >= REGADDR_TIME_MIN) && (opaddr <= REGADDR_TIME_MAX)) //时间
        {
            if(flag_time == FALSE)
            {
                temptime = RTC_ReadTime();
                flag_time = TRUE;
            }
            
            regdata = Modbus_GetRTCRegData(opaddr, temptime);                        
        }
        else if((opaddr >= REGADDR_VERSIONINFO_MIN) && (opaddr <= REGADDR_VERSIONINFO_MAX)) //版本信息
        {
            regdata = Modbus_GetVersionInfoRegData(opaddr);                    
        }
        else if((opaddr >= REGADDR_PARA_MIN) && (opaddr <= REGADDR_PARA_MAX)) //参数
        {
            regdata = Modbus_GetParameterRegData(opaddr);                    
        }
        else if((opaddr >= REGADDR_FACTORYPARA_MIN) && (opaddr <= REGADDR_FACTORYPARA_MAX)) //厂内参数
        {
            regdata = Modbus_GetFactoryParaRegData(opaddr);                   
        }
        else if((opaddr >= REGADDR_YXYC_MIN) && (opaddr <= REGADDR_YXYC_MAX))  //遥信遥测
        {
            switch(opaddr)
            {
                //遥信
                case REGADDR_YXYC_YX:
                {
                    regdata = g_FinalYX.Group.OutYX.All;
                    break;
                }
                case REGADDR_YXYC_YX + 1:
                {
                    regdata = g_FinalYX.Group.BhYX.All;
                    break;
                }
                case REGADDR_YXYC_YX + 2:
                {
                    regdata = g_FinalYX.Group.SysYX.All;
                    break;
                }
                //遥测
                case REGADDR_YXYC_VOLTAGE:
                {
                    regdata = FloatAllYcVal2.Item.Ua * 10;                
                    break;
                }
                case REGADDR_YXYC_VOLTAGE + 1:
                {
                    regdata = FloatAllYcVal2.Item.Ub * 10;                
                    break;
                }
                case REGADDR_YXYC_VOLTAGE + 2:
                {
                    regdata = FloatAllYcVal2.Item.Uc * 10;                
                    break;
                }
                case REGADDR_YXYC_CURRENT:
                {
                    regdata = FloatAllYcVal2.Item.Iap * 100;                
                    break;
                }
                case REGADDR_YXYC_CURRENT + 1:
                {
                    regdata = FloatAllYcVal2.Item.Ibp * 100;                
                    break;
                }
                case REGADDR_YXYC_CURRENT + 2:
                {
                    regdata = FloatAllYcVal2.Item.Icp * 100;                
                    break;
                }
                case REGADDR_YXYC_POWER_P:
                {
                    value32s = FloatAllYcVal2.Item.Ps;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 1:
                {
                    value32s = FloatAllYcVal2.Item.Ps;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 2:
                {
                    value32s = FloatAllYcVal2.Item.Pa;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 3:
                {
                    value32s = FloatAllYcVal2.Item.Pa;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 4:
                {
                    value32s = FloatAllYcVal2.Item.Pb;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 5:
                {
                    value32s = FloatAllYcVal2.Item.Pb;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 6:
                {
                    value32s = FloatAllYcVal2.Item.Pc;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_P + 7:
                {
                    value32s = FloatAllYcVal2.Item.Pc;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q:
                {
                    value32s = FloatAllYcVal2.Item.Qs;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 1:
                {
                    value32s = FloatAllYcVal2.Item.Qs;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 2:
                {
                    value32s = FloatAllYcVal2.Item.Qa;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 3:
                {
                    value32s = FloatAllYcVal2.Item.Qa;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 4:
                {
                    value32s = FloatAllYcVal2.Item.Qb;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 5:
                {
                    value32s = FloatAllYcVal2.Item.Qb;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 6:
                {
                    value32s = FloatAllYcVal2.Item.Qc;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_Q + 7:
                {
                    value32s = FloatAllYcVal2.Item.Qc;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_S:
                {
                    value32s = FloatAllYcVal2.Item.Ss;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 1:
                {
                    value32s = FloatAllYcVal2.Item.Ss;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 2:
                {
                    value32s = FloatAllYcVal2.Item.Sa;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 3:
                {
                    value32s = FloatAllYcVal2.Item.Sa;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 4:
                {
                    value32s = FloatAllYcVal2.Item.Sb;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 5:
                {
                    value32s = FloatAllYcVal2.Item.Sb;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 6:
                {
                    value32s = FloatAllYcVal2.Item.Sc;
                    regdata = value32s >> 16;                
                    break;
                }
                case REGADDR_YXYC_POWER_S + 7:
                {
                    value32s = FloatAllYcVal2.Item.Sc;
                    regdata = value32s;                
                    break;
                }
                case REGADDR_YXYC_FACTOR:
                {
                    value16s = FloatAllYcVal2.Item.Cos * 1000; 
                    regdata = value16s;               
                    break;
                }
                case REGADDR_YXYC_FACTOR + 1:
                {
                    value16s = FloatAllYcVal2.Item.Cosa * 1000;
                    regdata = value16s;                    
                    break;
                }
                case REGADDR_YXYC_FACTOR + 2:
                {
                    value16s = FloatAllYcVal2.Item.Cosb * 1000; 
                    regdata = value16s;
                    break;
                }
                case REGADDR_YXYC_FACTOR + 3:
                {
                    value16s = FloatAllYcVal2.Item.Cosc * 1000; 
                    regdata = value16s;
                    break;
                }
                case REGADDR_YXYC_FREQUENCE:
                {
                    regdata = 50 * 100;                
                    break;
                }
                //电能
                case REGADDR_YXYC_ENERGY_P:
                case REGADDR_YXYC_ENERGY_P + 1:
                case REGADDR_YXYC_ENERGY_P + 2:
                case REGADDR_YXYC_ENERGY_P + 3:
                case REGADDR_YXYC_ENERGY_P + 4:
                case REGADDR_YXYC_ENERGY_P + 5:
                case REGADDR_YXYC_ENERGY_P + 6:
                case REGADDR_YXYC_ENERGY_P + 7:
                case REGADDR_YXYC_ENERGY_P + 8:
                case REGADDR_YXYC_ENERGY_P + 9:
                case REGADDR_YXYC_ENERGY_P + 10:
                case REGADDR_YXYC_ENERGY_P + 11:
                case REGADDR_YXYC_ENERGY_P + 12:
                case REGADDR_YXYC_ENERGY_P + 13:
                case REGADDR_YXYC_ENERGY_P + 14:
                case REGADDR_YXYC_ENERGY_P + 15:
                {
                    if(flag_energy != TRUE)
                    {
                        GetEnergyDataKwh100(&tempenergy);
                        flag_energy = TRUE;
                    }
                    
                    regdata = Modbus_GetPEnergyOneRegData(opaddr, tempenergy);                                    
                    break;
                }
                case REGADDR_YXYC_ENERGY_Q:
                case REGADDR_YXYC_ENERGY_Q + 1:
                case REGADDR_YXYC_ENERGY_Q + 2:
                case REGADDR_YXYC_ENERGY_Q + 3:
                case REGADDR_YXYC_ENERGY_Q + 4:
                case REGADDR_YXYC_ENERGY_Q + 5:
                case REGADDR_YXYC_ENERGY_Q + 6:
                case REGADDR_YXYC_ENERGY_Q + 7:
                case REGADDR_YXYC_ENERGY_Q + 8:
                case REGADDR_YXYC_ENERGY_Q + 9:
                case REGADDR_YXYC_ENERGY_Q + 10:
                case REGADDR_YXYC_ENERGY_Q + 11:
                case REGADDR_YXYC_ENERGY_Q + 12:
                case REGADDR_YXYC_ENERGY_Q + 13:
                case REGADDR_YXYC_ENERGY_Q + 14:
                case REGADDR_YXYC_ENERGY_Q + 15:
                {
                    if(flag_energy != TRUE)
                    {
                        GetEnergyDataKwh100(&tempenergy);
                        flag_energy = TRUE;
                    }
                    
                    regdata = Modbus_GetQEnergyOneRegData(opaddr, tempenergy);                    
                    break;
                }
                default:
                    break;                    
            }        
        }
        else if((opaddr >= REGADDR_SOE_MIN) && (opaddr <= REGADDR_SOE_MAX)) //SOE
        {
            if(opaddr == REGADDR_SOE_RECORDNUM)
            {
                regdata = GetSOERecordNumber();
            }
            else if((opaddr >= REGADDR_SOE_CURRENT) && (opaddr < REGADDR_SOE_DATA))
            {
                if(flag_currentsoe != TRUE)
                {
                    tempsoe = GetLoraCurentSoeRecord();
                    flag_currentsoe = TRUE;
                }
                regdata = Modbus_GetSOERecordRegData(opaddr - REGADDR_SOE_CURRENT, tempsoe);
            }
            else
            {
                recordnum = (opaddr - REGADDR_SOE_DATA) / SOE_REGNUM;
                recordreg = (opaddr - REGADDR_SOE_DATA) % SOE_REGNUM;
                flagnum = recordnum / 32;
                flagbit = recordnum % 32;
                if((flag_soe[flagnum] & (1 << flagbit)) != 1)
                {
                    GetSOERecord(recordnum + 1, &tempsoe);
                    flag_soe[flagnum] |= 1 << flagbit;
                }
                regdata = Modbus_GetSOERecordRegData(recordreg, tempsoe);
            }
        
        }
        else if((opaddr >= REGADDR_YKRECORD_MIN) && (opaddr <= REGADDR_YKRECORD_MAX))
        {
            if(opaddr == REGADDR_YKRECORD_RECORDNUM)
            {
                regdata = GetYKRecordNumber();
            }
            else
            {
                recordnum = (opaddr - REGADDR_YKRECORD_DATA) / YKRECORD_REGNUM;
                recordreg = (opaddr - REGADDR_YKRECORD_DATA) % YKRECORD_REGNUM;
                flagnum = recordnum / 32;
                flagbit = recordnum % 32;
                if((flag_ykrecord[flagnum] & (1 << flagbit)) != 1)
                {
                    GetYKRecord(recordnum + 1, &tempykrecord);
                    flag_ykrecord[flagnum] |= 1 << flagbit;
                }
                regdata = Modbus_GetYKRecordRegData(recordreg, tempykrecord);
            }
        
        }
        else if((opaddr >= REGADDR_EVENTRECORD_MIN) && (opaddr <= REGADDR_EVENTRECORD_MAX))
        {
            if(opaddr == REGADDR_EVENTRECORD_RECORDNUM)
            {
                regdata = GetEventRecordNumber();
            }
            else
            {
                recordnum = (opaddr - REGADDR_EVENTRECORD_DATA) / EVENTRECORD_REGNUM;
                recordreg = (opaddr - REGADDR_EVENTRECORD_DATA) % EVENTRECORD_REGNUM;
                flagnum = recordnum / 32;
                flagbit = recordnum % 32;
                if((flag_eventrecord[flagnum] & (1 << flagbit)) != 1)
                {
                    GetEventRecord(recordnum + 1, &tempeventrecord);
                    flag_eventrecord[flagnum] |= 1 << flagbit;
                }
                regdata = Modbus_GetEventRecordRegData(recordreg, tempeventrecord);
            }
        
        }
        else if((opaddr >= REGADDR_HOURFREEZE_MIN) && (opaddr <= REGADDR_HOURFREEZE_MAX)) //小时冻结
        {
            if(opaddr == REGADDR_HOURFREEZE_RECORDNUM)
            {
                regdata = GetHourFreezeNumber();
            }
            else
            {
                recordnum = (opaddr - REGADDR_HOURFREEZE_DATA) / HOURFREEZE_REGNUM;
                recordreg = (opaddr - REGADDR_HOURFREEZE_DATA) % HOURFREEZE_REGNUM;
                flagnum = recordnum / 32;
                flagbit = recordnum % 32;
                if((flag_hourfreeze[flagnum] & (1 << flagbit)) != 1)
                {
                    GetHourFreeze(recordnum + 1, &temphourfreeze);
                    flag_hourfreeze[flagnum] |= 1 << flagbit;
                }
                regdata = Modbus_GetHourFreezeRegData(recordreg, temphourfreeze);
            }
        
        }
        else
        {
            regdata = 0;
        }                     
           
        Modbus_PutData_Uint16(regdata, &responsebuf[2 * n]);                
    }
    *responselen += 2 * regcount;   
}


/**********************************************************************
//函数名称： Modbus_Func05HAction
//函数功能： 功能码05H执行
//输入参数： regaddr：寄存器地址，  data：数据
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Func05HAction(Uint16 regaddr, Uint16 data)
{
    Uint8 cmd = 0;
    
    switch(regaddr)
    {
        case REGADDR_YKCMD_DO1:
        {
            if(data == 0xFF00)
            {
                cmd = EXPROTCMD_TRIP; //跳闸
            }
            else
            {
                cmd = EXPROTCMD_CLOSE; //合闸
            }
            ReceiveExportCTL(EXPORTtNUM_1, cmd);
            ReceiveYKCmd(regaddr, data);
            break;
        }
        case REGADDR_FACTORYYKCMD_FACTORYMODE:
        {
            if(data == 0xFF00)
            {
                g_FactoryMode = TRUE;
                g_RunYX.Group.SysYX.Bit.DbgMode = 1;
            }
            else
            {
                g_FactoryMode = FALSE;
                g_RunYX.Group.SysYX.Bit.DbgMode = 0;
            }
            break;
        }
        case REGADDR_FACTORYYKCMD_INIT_ALL:
        {
            g_YKCmdFlag.InitAllData = 1;
            break;
        }
        case REGADDR_FACTORYYKCMD_INIT_PARA:
        {
            g_YKCmdFlag.InitPara = 1;
            break;
        }
        case REGADDR_FACTORYYKCMD_INIT_HISTORY:
        { 
            g_YKCmdFlag.ClearHistoryData = 1;            
            break;
        }
        case REGADDR_FACTORYYKCMD_AUTOCALIBRATE:
        {
            g_AutoCalibrate.CalibrateFlag = 1;
            break;
        }
        case REGADDR_FACTORYYKCMD_RS485PRINT:
        {
            if(data == 0xFF00)
            {
                g_RS485PrintFlag = TRUE;
            }
            else
            {
                g_RS485PrintFlag = FALSE;
            }            
            break;
        }
        case REGADDR_FACTORYYKCMD_COEFF:
        {
            g_YKCmdFlag.ClearCoeff = 1;
            break;
        }
        default:
            break;
    }
}


/**********************************************************************
//函数名称： Modbus_CheckOneRegisterDataIsValid
//函数功能： 检查一个寄存器数据的有效性
//输入参数： regaddr：寄存器地址，  data：数据
//输出参数： 
//返回值：FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_CheckOneRegisterDataIsValid(Uint16 regaddr, Uint16 data)
{
    Uint8 ret = TRUE;
    
    if((regaddr >= REGADDR_PARA_MIN) && (regaddr <= REGADDR_PARA_MAX))
    {
        regaddr -= REGADDR_PARA_MIN;
        if((data < ParaRangeList[regaddr].Min) || (data > ParaRangeList[regaddr].Max))
        {
            ret = FALSE;
        }    
    }
    else if((regaddr >= REGADDR_FACTORYPARA_MIN) && (regaddr <= REGADDR_FACTORYPARA_MAX))
    {
        regaddr -= REGADDR_FACTORYPARA_MIN; 
        if((data < FactoryParaRangeList[regaddr].Min) || (data > FactoryParaRangeList[regaddr].Max))
        {
            ret = FALSE;
        }
    }
    else
    {
        ret = FALSE;
    }
    
    return ret;
}


/**********************************************************************
//函数名称： Modbus_CheckDataIsValid
//函数功能： 检查数据有效性
//输入参数： regaddr：寄存器起始地址，  regcount：寄存器个数， buf：数据BUF，第一个地址即是数据
//输出参数： 
//返回值：FALSE,  TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_CheckDataIsValid(Uint16 regaddr, Uint16 regcount, Uint8 *buf)
{
    Uint8 ret = TRUE;
    Uint16 data = 0;
    Uint16 opaddr = 0;
    TimeStructType temptime = {0};
    
    if((regaddr >= REGADDR_TIME_MIN) && (regaddr <= REGADDR_TIME_MAX)) //时间特殊处理
    {
        temptime.Year = buf[0];
        temptime.Month = buf[1];
        temptime.Day = buf[2];
        temptime.Hour = buf[3];
        temptime.Minute = buf[4];
        temptime.Second = buf[5];
        temptime.Msecond = Modbus_GetData_Uint16(&buf[6]);

        if(Check_TimeValide(temptime) != TRUE)
        {
            ret = FALSE;
        }            
    }
    else
    {
        for(Uint16 n = 0; n < regcount; n++)
        {
            opaddr = regaddr + n;
            data = Modbus_GetData_Uint16(&buf[n * 2]);
            
            //检查单个寄存器数据有效性
            if(Modbus_CheckOneRegisterDataIsValid(opaddr, data) != TRUE)
            {
                ret = FALSE;
                break;
            }
        }
    }
    
    return ret;
}


/**********************************************************************
//函数名称： Modbus_Func10HPresetRegister
//函数功能： 预制寄存器
//输入参数： regaddr：寄存器起始地址，  regcount：寄存器个数， buf：数据BUF，第一个地址即是数据
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Func10HPresetRegister(Uint16 regaddr, Uint16 regcount, Uint8 *buf)
{  
    Uint16 data = 0;
    Uint16 opaddr = 0;
    TimeStructType temptime = {0};
    
    Uint8 flag_time = FALSE;
    Uint8 flag_commonpara = FALSE;
    Uint8 flag_protectpara = FALSE;
    Uint8 flag_coeffpara = FALSE;
    
    //如果修改时间的话先把时间读回来
    if((regaddr >= REGADDR_TIME_MIN) && (regaddr <= REGADDR_TIME_MAX))
    {
        temptime = RTC_ReadTime();
    }
    
    for(Uint16 n = 0; n < regcount; n++)
    {
        opaddr = regaddr + n;
        data = Modbus_GetData_Uint16(&buf[n * 2]);
        
        switch(opaddr)
        {
            //日期时间
            case REGADDR_TIME_MIN:
            {
                temptime.Year = data >> 8;
                temptime.Month = data & 0xFF;
                flag_time = TRUE;
                break;
            }
            case REGADDR_TIME_MIN + 1:
            {
                temptime.Day = data >> 8;
                temptime.Hour = data & 0xFF;
                flag_time = TRUE;
                break;
            }
            case REGADDR_TIME_MIN + 2:
            {
                temptime.Minute = data >> 8;
                temptime.Second = data & 0xFF;
                flag_time = TRUE;
                break;
            }
            case REGADDR_TIME_MIN + 3:
            {
                temptime.Msecond = data;
                flag_time = TRUE;
                break;
            }
            //参数
            case REGADDR_PARA_LORAPARA: //lora模块地址
            {
                g_AllParameter.CommonPara.LoraAddr = data;
                g_ParaChangeFlag.LoraPara = TRUE;                             
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_LORAPARA + 1: //lora模块信道
            {
                g_AllParameter.CommonPara.LoraChannel = data;
                g_ParaChangeFlag.LoraPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_LORAPARA + 2: //lora目的地址
            {
                g_AllParameter.CommonPara.LoraDstAddr = data;
                g_ParaChangeFlag.LoraPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_LORAPARA + 3: //lora目的信道
            {
                g_AllParameter.CommonPara.LoraDstChannel = data;
                g_ParaChangeFlag.LoraPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DEVICEADDR:
            {
                g_AllParameter.CommonPara.DeviceAddr = data;
                flag_commonpara = TRUE;
                break;
            }            
            case REGADDR_PARA_CT:
            {
                g_AllParameter.CommonPara.CTPrimary = data;
                g_ParaChangeFlag.CoeffPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DOPULSEWIDTH:
            {
                g_AllParameter.CommonPara.DOPulseWidth = data;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_CT_SECOND:
            {
                g_AllParameter.CommonPara.CTSecond = data;
                g_ParaChangeFlag.CoeffPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DI:
            {
                g_AllParameter.CommonPara.DI1InitState = data;
                g_ParaChangeFlag.DIPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DI + 1:
            {
                g_AllParameter.CommonPara.DI1Config = data;
                g_ParaChangeFlag.DIPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DI + 2:
            {
                g_AllParameter.CommonPara.DI2InitState = data;
                g_ParaChangeFlag.DIPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_DI + 3:
            {
                g_AllParameter.CommonPara.DI2Config = data;
                g_ParaChangeFlag.DIPara = TRUE;
                flag_commonpara = TRUE;
                break;
            }
            case REGADDR_PARA_PROTECT_OVERVOLTAGE:
            case REGADDR_PARA_PROTECT_OVERVOLTAGE + 1:
            case REGADDR_PARA_PROTECT_OVERVOLTAGE + 2:
            {
                switch(opaddr - REGADDR_PARA_PROTECT_OVERVOLTAGE)
                {
                    case 0:
                        g_AllParameter.ProtectPara.OverVoltage_Switch = data;
                        break;
                    case 1:
                        g_AllParameter.ProtectPara.OverVoltage_Value = data;
                        break;
                    case 2:
                        g_AllParameter.ProtectPara.OverVoltage_Delay = data;
                        break;
                    default:
                        break;
                }                
                g_ParaChangeFlag.ProtectPara = TRUE;
                flag_protectpara = TRUE;
                break;
            }
            case REGADDR_PARA_PROTECT_LOWVOLTAGE:
            case REGADDR_PARA_PROTECT_LOWVOLTAGE + 1:
            case REGADDR_PARA_PROTECT_LOWVOLTAGE + 2:
            {
                switch(opaddr - REGADDR_PARA_PROTECT_LOWVOLTAGE)
                {
                    case 0:
                        g_AllParameter.ProtectPara.LowVoltage_Switch = data;
                        break;
                    case 1:
                        g_AllParameter.ProtectPara.LowVoltage_Value = data;
                        break;
                    case 2:
                        g_AllParameter.ProtectPara.LowVoltage_Delay = data;
                        break;
                    default:
                        break;
                }
                g_ParaChangeFlag.ProtectPara = TRUE;
                flag_protectpara = TRUE;
                break;
            }
            case REGADDR_PARA_PROTECT_BREAKPHASE:
            case REGADDR_PARA_PROTECT_BREAKPHASE + 1:
            case REGADDR_PARA_PROTECT_BREAKPHASE + 2:
            {
                switch(opaddr - REGADDR_PARA_PROTECT_BREAKPHASE)
                {
                    case 0:
                        g_AllParameter.ProtectPara.BreakPhase_Switch = data;
                        break;
                    case 1:
                        g_AllParameter.ProtectPara.BreakPhase_Value = data;
                        break;
                    case 2:
                        g_AllParameter.ProtectPara.BreakPhase_Delay = data;
                        break;
                    default:
                        break;
                }
                g_ParaChangeFlag.ProtectPara = TRUE;
                flag_protectpara = TRUE;
                break;
            }
            //通道系数
            case REGADDR_FACTORYPARA_COEFF:
            case REGADDR_FACTORYPARA_COEFF + 1:
            case REGADDR_FACTORYPARA_COEFF + 2:
            case REGADDR_FACTORYPARA_COEFF + 3:
            case REGADDR_FACTORYPARA_COEFF + 4:
            case REGADDR_FACTORYPARA_COEFF + 5:
            {
                switch(opaddr - REGADDR_FACTORYPARA_COEFF)
                {
                    case 0:
                        g_AllParameter.CoeffPara.CoeffUa = data;
                        break;
                    case 1:
                        g_AllParameter.CoeffPara.CoeffUb = data;
                        break;
                    case 2:
                        g_AllParameter.CoeffPara.CoeffUc = data;
                        break;
                    case 3:
                        g_AllParameter.CoeffPara.CoeffIa = data;
                        break;
                    case 4:
                        g_AllParameter.CoeffPara.CoeffIb = data;
                        break;
                    case 5:
                        g_AllParameter.CoeffPara.CoeffIc = data;
                        break;
                    default:
                        break;
                }
                g_ParaChangeFlag.CoeffPara = TRUE;
                flag_coeffpara = TRUE;
                break;
            }
            case REGADDR_PARA_UMAX:
            {
                g_AllParameter.CoeffPara.UMaxValue = data;
                g_ParaChangeFlag.CoeffPara = TRUE;
                flag_coeffpara = TRUE;
                break;
            }
            case REGADDR_PARA_IMAX:
            {
                g_AllParameter.CoeffPara.IMaxValue = data;
                g_ParaChangeFlag.CoeffPara = TRUE;
                flag_coeffpara = TRUE;
                break;
            }
            default:
                break;
        }
    }
    
    if(flag_time == TRUE)
    {
        RTC_WriteTime(temptime);
    }
    
    if(flag_commonpara == TRUE)
    {
        Para_SaveCommonPara();
    }
    
    if(flag_protectpara == TRUE)
    {
        Para_SaveProtectPara();
    }
    
    if(flag_coeffpara == TRUE)
    {
        Para_SaveCoeffPara();
    }   
}



/**********************************************************************
//函数名称： Modbus_FillUpAbnormalResponse
//函数功能： 不正常响应
//输入参数： invalidcode：不正常代码，见定义ErrNumber， rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_FillUpAbnormalResponse(Uint8 invalidcode, Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{  
    responsebuf[ADDR_ADDR] = rxbuf[ADDR_ADDR];
    responsebuf[ADDR_FUNC] = rxbuf[ADDR_FUNC] | 0x80;
    responsebuf[ADDR_DATA] = invalidcode;
    *responselen = ADDR_DATA + 1;
    
    Modbus_FillUpCRCToBuf(responsebuf, responselen);
}


/**********************************************************************
//函数名称： Modbus_CheckRegAddrIsValid
//函数功能： 检查寄存器地址有效性
//输入参数： function：功能码，见定义FunctionList， regaddr：寄存器地址， regcount：寄存器个数， 
//输出参数： 
//返回值：FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_CheckRegAddrIsValid(Uint8 function, Uint16 regaddr, Uint8 regcount)
{
    Uint8 ret = FALSE;
    
    if(regcount > MODBUS_MAXREGCOUNT) //超过寄存器最大个数，返回 FALSE
    {
        return FALSE;
    }
    
    ret = Modbus_IsRegAddrValid(function, regaddr, regcount);
    
    return ret;
}


/**********************************************************************
//函数名称： Modbus_Func03HFillUpResonseData
//函数功能： 功能码03H
//输入参数： rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Func03HFillUpResonseData(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    Uint16 regaddr = 0;
    Uint16 regcount = 0;   
    
    regaddr = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA]);
    regcount = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA + 2]);
    
    //地址、功能码、长度
    responsebuf[ADDR_ADDR] = rxbuf[ADDR_ADDR];
    responsebuf[ADDR_FUNC] = rxbuf[ADDR_FUNC];
    responsebuf[ADDR_DATA] = regcount * 2;
    *responselen = ADDR_DATA + 1;
    
    //寄存器数据
    Modbus_Func03HFillUpRegData(regaddr, regcount, &responsebuf[ADDR_DATA + 1], responselen);
    
    //CRC
    Modbus_FillUpCRCToBuf(responsebuf, responselen);
}


/**********************************************************************
//函数名称： Modbus_ResponseFunc03H
//函数功能： 功能码03H
//输入参数： rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_ResponseFunc03H(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    Uint8 function = 0;
    Uint16 regaddr = 0;
    Uint16 regcount = 0;
    
    function = rxbuf[ADDR_FUNC];
    regaddr = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA]);
    regcount = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA + 2]);
    
    if(Modbus_CheckRegAddrIsValid(function, regaddr, regcount) != FALSE)
    {
        Modbus_Func03HFillUpResonseData(rxbuf, rxlen, responsebuf, responselen);    
    }
    else
    {
        Modbus_FillUpAbnormalResponse(ERR_InvalidAddr, rxbuf, rxlen, responsebuf, responselen);
    }
}


/**********************************************************************
//函数名称： Modbus_ResponseFunc05H
//函数功能： 功能码05H
//输入参数： rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_ResponseFunc05H(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    Uint8 function = 0;
    Uint16 regaddr = 0;
    Uint16 data = 0;
    
    function = rxbuf[ADDR_FUNC];
    regaddr = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA]);
    data = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA + 2]);
    
    if(Modbus_CheckRegAddrIsValid(function, regaddr, 1) != FALSE)
    {
        if((data == 0x0000) || (data == 0xFF00))
        {
            Modbus_Func05HAction(regaddr, data);            
            //应答帧
            memcpy(responsebuf, rxbuf, rxlen);
            *responselen = rxlen;
        }
        else  //非法数据
        {
            Modbus_FillUpAbnormalResponse(ERR_InvalidData, rxbuf, rxlen, responsebuf, responselen);
        }    
    }
    else //非法地址
    {
        Modbus_FillUpAbnormalResponse(ERR_InvalidAddr, rxbuf, rxlen, responsebuf, responselen);
    }
}


/**********************************************************************
//函数名称： Modbus_ResponseFunc10H
//函数功能： 功能码10H
//输入参数： rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Func10HFillUpResponseData(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    memcpy(responsebuf, rxbuf, 6);
    *responselen = 6;
    
    Modbus_FillUpCRCToBuf(responsebuf, responselen);
}


/**********************************************************************
//函数名称： Modbus_ResponseFunc10H
//函数功能： 功能码10H
//输入参数： rxbuf：接收帧BUF， rxlen：接收帧长度， 
//输出参数： responsebuf：应答BUF， responselen：应答数据长度
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_ResponseFunc10H(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    Uint8 function = 0;
    Uint16 regaddr = 0;
    Uint16 regcount = 0;
    
    function = rxbuf[ADDR_FUNC];
    regaddr = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA]);
    regcount = Modbus_GetData_Uint16(&rxbuf[ADDR_DATA + 2]);
    
    if(Modbus_CheckRegAddrIsValid(function, regaddr, regcount) != FALSE)
    {
        if(Modbus_CheckDataIsValid(regaddr, regcount, &rxbuf[ADDR_DATA + 5]) != FALSE)
        {
            Modbus_Func10HPresetRegister(regaddr, regcount, &rxbuf[ADDR_DATA + 5]);
            Modbus_Func10HFillUpResponseData(rxbuf, rxlen, responsebuf, responselen);
        }
        else //非法数据
        {
            Modbus_FillUpAbnormalResponse(ERR_InvalidData, rxbuf, rxlen, responsebuf, responselen);
        }          
    }
    else //非法地址
    {
        Modbus_FillUpAbnormalResponse(ERR_InvalidAddr, rxbuf, rxlen, responsebuf, responselen);
    }
}


/**********************************************************************
//函数名称： Modbus_FindValidFrame
//函数功能： 找到有效帧
//输入参数： pRingBuff：环形缓冲区； slaveaddr：从机地址； 
//输出参数： validframe：有效帧BUF;  framelen：有效帧长度
//返回值：FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_FindValidFrame(CRingBuff *pRingBuff, Uint8 slaveaddr, Uint8 *validframe, Uint32 *framelen)
{
	u32 i=0,k=0;
	u32 *pUnHandled_DataLength,*pWritePostion;
	u32 ReadPostion=0;
	u8  TempBuff[UART_DATA_BUFF_COUNT];
    Uint32 TempBufflength = 0;
	u8  Flag_FindValidFrame = TRUE;
    Uint16 framecrc = 0, calcrc = 0;
    Uint8 tvalue = 0;
    	
	pUnHandled_DataLength = &(pRingBuff->DataLength);
	pWritePostion = &(pRingBuff->P_Write);
						
	while(1)
	{
		if( *pUnHandled_DataLength < 8) 	
			break;		
		
		if(*pWritePostion >= *pUnHandled_DataLength)
			ReadPostion = *pWritePostion - *pUnHandled_DataLength;
		else
			ReadPostion = *pWritePostion + UART_DATA_BUFF_COUNT - *pUnHandled_DataLength;
		
		Flag_FindValidFrame = TRUE;
		
		for(i = 0;i < *pUnHandled_DataLength;i++)
		{			
            if(pRingBuff->Data[ReadPostion] == slaveaddr) //地址正确
            {
                TempBufflength = *pUnHandled_DataLength;
                for(k = 0;k < TempBufflength;k++)
                {
                    TempBuff[k] = pRingBuff->Data[ReadPostion];
                    ReadPostion = RingBufferPointAddOne(ReadPostion, UART_DATA_BUFF_COUNT);
                    			
                }
                switch(TempBuff[1])
                {
                    case FUNC_03H:
                    case FUNC_05H:
                    {
                        calcrc = Modbus_CRC16(&TempBuff[0], 6);
                        framecrc = Modbus_GetData_Uint16(&TempBuff[6]);
                        if(calcrc == framecrc)
                        {
                            memcpy(validframe, TempBuff, 8);
                            *pUnHandled_DataLength -= 8;
                            *framelen = 8;
//                            return TRUE; //找到正确帧，返回
                        }
                        else
                        {
                            Flag_FindValidFrame = FALSE;
                        }                            
                        break;
                    }
                    case FUNC_10H:
                    {
                        tvalue = TempBuff[6];
                        if(TempBufflength >= (7 + tvalue + 2)) 
                        {
                            if((7 + tvalue + 2) <= MODBUS_MAXDATALEN)
                            {
                                calcrc = Modbus_CRC16(&TempBuff[0], 7 + tvalue);
                                framecrc = Modbus_GetData_Uint16(&TempBuff[7 + tvalue]);
                                if(calcrc == framecrc)
                                {
                                    memcpy(validframe, TempBuff, (7 + tvalue + 2));
                                    *pUnHandled_DataLength -= (7 + tvalue + 2);
                                    *framelen = (7 + tvalue + 2);
                                }
                                else
                                {
                                    Flag_FindValidFrame = FALSE;
                                }                            
                            }
                            else  //长度超过最大值，按照错误帧处理
                            {
                                Flag_FindValidFrame = FALSE; 
                            }                        
                        }
                        else  //长度不够,直接返回
                        {
                            return FALSE; 
                        }                                                  
                        break;
                    }
                    default:
                    {                        
                        Flag_FindValidFrame = FALSE;                        
                        break;
                    }
                }            
            }
            else if(pRingBuff->Data[ReadPostion] == MODBUS_BROADCASTADDR) //广播地址  内部扩展的一个特殊命令 ys20210111
            {
                TempBufflength = *pUnHandled_DataLength;
                for(k = 0;k < TempBufflength;k++)
                {
                    TempBuff[k] = pRingBuff->Data[ReadPostion];
                    ReadPostion = RingBufferPointAddOne(ReadPostion, UART_DATA_BUFF_COUNT);
                    			
                }
                //只识别读一个设备地址的广播命令
                calcrc = Modbus_CRC16(&TempBuff[0], 6);
                framecrc = Modbus_GetData_Uint16(&TempBuff[6]);
                if((TempBuff[1] == FUNC_03H)
                    && (TempBuff[2] == ((REGADDR_PARA_DEVICEADDR >> 8) & 0xFF)) && (TempBuff[3] == (REGADDR_PARA_DEVICEADDR & 0xFF))
                    && (TempBuff[4] == 0) && (TempBuff[5] == 1)
                    && (calcrc == framecrc))
                {
                    memcpy(validframe, TempBuff, 8);
                    *pUnHandled_DataLength -= 8;
                    *framelen = 8;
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
				if(*pUnHandled_DataLength == 0)
                {
					return FALSE;
                }
				else
                {
					break;
                }
			}
            else
            {
                return TRUE; //找到正确帧，返回
            }
		}
	} 
    
    return FALSE;    
}


/**********************************************************************
//函数名称： Modbus_FindValidFrameFromBuf
//函数功能： 找到有效帧
//输入参数： buf：数据BUF； buflen:数据长度   slaveaddr：从机地址； 
//输出参数： validframe：有效帧BUF;  framelen：有效帧长度
//返回值：剩余长度
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint32 Modbus_FindValidFrameFromBuf(Uint8 *buf, Uint32 buflen, Uint16 slaveaddr, Uint8 *validframe, Uint32 *framelen)
{
    Uint32 i = 0;
    Uint32 remain_data_len = 0; //剩余数据长度
    Uint8 funccode = 0; //功能码    
    Uint16 framecrc = 0, calcrc = 0;
    Uint8 tvalue = 0;
    	
    remain_data_len = buflen;
    	
    for(i = 0; i < buflen; i++)
    {
        if(remain_data_len < 5) //长度不够，退出
        {
            break;
        }
        
        if((buf[i + ADDR_ADDR] == (slaveaddr >> 8)) && (buf[i + ADDR_ADDR + 1] == (slaveaddr & 0xFF)))
        {
            funccode = buf[i + ADDR_FUNC];
            if((funccode == FUNC_03H) || (funccode == FUNC_05H))
            {
                if(remain_data_len < 9) //长度不够，退出
                {
                    break;
                }
                calcrc = Modbus_CRC16(&buf[i], 7);
                framecrc = Modbus_GetData_Uint16(&buf[i + 7]);
                if(calcrc == framecrc)
                {
                    memcpy(validframe, &buf[i], 9);
                    remain_data_len -= 9;
                    *framelen = 9;
                }
                else
                {
                    remain_data_len--;
                }
            
            }
            else if(funccode == FUNC_10H)
            {
                tvalue = buf[i + 7]; //长度
                if(remain_data_len < (8 + tvalue + 2)) //长度不够，退出
                {
                    break;
                }
                
                if((8 + tvalue + 2) <= MODBUS_MAXDATALEN)
                {
                    calcrc = Modbus_CRC16(&buf[i], 8 + tvalue);
                    framecrc = Modbus_GetData_Uint16(&buf[i + 8 + tvalue]);
                    if(calcrc == framecrc)
                    {
                        memcpy(validframe, &buf[i], (8 + tvalue + 2));
                        remain_data_len -= (8 + tvalue + 2);
                        *framelen = (8 + tvalue + 2);
                    }
                    else
                    {
                        remain_data_len--;
                    } 
                }
                else   //长度超过协议规定的最大长度，按照错误处理
                {
                    remain_data_len--;
                }               
            }          
        }
        else
        {
            remain_data_len--;
        }  
    }   

    return remain_data_len;
}


/**********************************************************************
//函数名称： Modbus_CheckFrameValid
//函数功能： 检查帧有效性    注意：这个函数是按照buflen个数据全部是帧数据进行处理的
//输入参数： buf：数据BUF,    buflen:数据长度   slaveaddr：从机地址； 
//输出参数： 
//返回值：FALSE, TRUE
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Modbus_CheckFrameValid(Uint8 *buf, Uint32 buflen, Uint8 slaveaddr)
{
    Uint8 ret = FALSE; 
    Uint16 framecrc = 0, calcrc = 0;
    Uint8 datalen = 0;
    
    if(buf[ADDR_ADDR] != slaveaddr) //地址不对
    {
        return FALSE;
    }
    
    switch(buf[ADDR_FUNC])
    {
        case FUNC_03H:        
        case FUNC_05H:
        {
            if(buflen == 8) //数据长度
            {
                calcrc = Modbus_CRC16(&buf[0], 6);
                framecrc = Modbus_GetData_Uint16(&buf[6]);
                
                if(calcrc == framecrc)
                {
                    ret = TRUE;
                }
            }        
            break;
        }
        case FUNC_10H:
        {
            datalen = buf[6];            
            if((buflen == (7 + datalen + 2)) && ((7 + datalen + 2) <= MODBUS_MAXDATALEN)) //数据长度判断
            {
                calcrc = Modbus_CRC16(&buf[0], datalen + 7);
                framecrc = Modbus_GetData_Uint16(&buf[datalen + 7]);
                
                if(calcrc == framecrc)
                {
                    ret = TRUE;
                }
            }
            break;
        }
        default:
            break;
    }
    
    return ret;  
}


/**********************************************************************
//函数名称： Modbus_Process
//函数功能： MODBUS处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Modbus_Process(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen)
{
    switch(rxbuf[ADDR_FUNC])
    {
        case FUNC_03H:
        {
            Modbus_ResponseFunc03H(rxbuf, rxlen, responsebuf, responselen);
            break;
        }
        case FUNC_05H:
        {
            Modbus_ResponseFunc05H(rxbuf, rxlen, responsebuf, responselen);
            break;
        }
        case FUNC_10H:
        {
            Modbus_ResponseFunc10H(rxbuf, rxlen, responsebuf, responselen);
            break;
        } 
        default: //无效功能码
        {
            Modbus_FillUpAbnormalResponse(ERR_InvalidFunc, rxbuf, rxlen, responsebuf, responselen);
        }            
    }
}
    
    

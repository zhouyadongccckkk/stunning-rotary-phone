#ifndef _MODBUSRTU_H
#define _MODBUSRTU_H


#include "datatype.h"
#include "ringbuffer.h"



//************************************************************//
//规约相关定义
//************************************************************//
#define MODBUS_MAXDATALEN 256 //规约报文最大长度
#define MODBUS_MAXREGCOUNT 125  //使用中，一帧支持的寄存器最大个数


#define MODBUS_BROADCASTADDR 0xFF  //广播地址, 只用于广播读取设备地址

//规约数据地址定义
enum ModbusDataAddrList
{
    ADDR_ADDR = 0x00,
    ADDR_FUNC = 0x01,
    ADDR_DATA = 0x02,
};


//功能码定义
enum FunctionList
{
    FUNC_03H = 0x03,
    FUNC_05H = 0x05,
    FUNC_10H = 0x10,
};


//错误代码
enum ErrNumber
{
    ERR_InvalidFunc = 1,  //非法功能码
    ERR_InvalidAddr = 2,  //非法地址
    ERR_InvalidData = 3,  //非法数据
};



//************************************************************//
//寄存器地址
//************************************************************//
//日期时间
#define REGADDR_TIME_MIN 0x0001  //范围
#define REGADDR_TIME_MAX 0x0004

//版本信息
#define REGADDR_VERSIONINFO_MIN 0x0008  //范围
#define REGADDR_VERSIONINFO_MAX 0x0009

//参数
#define REGADDR_PARA_MIN 0x0010  //范围
#define REGADDR_PARA_MAX 0x0038

#define REGADDR_PARA_LORAPARA  REGADDR_PARA_MIN
#define REGADDR_PARA_DEVICEADDR (REGADDR_PARA_MIN + 0x0006)
#define REGADDR_PARA_CT (REGADDR_PARA_MIN + 0x0007)
#define REGADDR_PARA_DOPULSEWIDTH (REGADDR_PARA_MIN + 0x0008)
#define REGADDR_PARA_CT_SECOND (REGADDR_PARA_MIN + 0x0009)
#define REGADDR_PARA_DI (REGADDR_PARA_MIN + 0x0010)
#define REGADDR_PARA_PROTECT_OVERVOLTAGE (REGADDR_PARA_MIN + 0x0020)
#define REGADDR_PARA_PROTECT_LOWVOLTAGE (REGADDR_PARA_MIN + 0x0023)
#define REGADDR_PARA_PROTECT_BREAKPHASE (REGADDR_PARA_MIN + 0x0026)


//遥信遥测
#define REGADDR_YXYC_MIN 0x0100  //范围
#define REGADDR_YXYC_MAX 0x014F

#define REGADDR_YXYC_YX REGADDR_YXYC_MIN
#define REGADDR_YXYC_VOLTAGE (REGADDR_YXYC_MIN + 0x0005)
#define REGADDR_YXYC_CURRENT (REGADDR_YXYC_MIN + 0x0008)
#define REGADDR_YXYC_POWER_P (REGADDR_YXYC_MIN + 0x000B)
#define REGADDR_YXYC_POWER_Q (REGADDR_YXYC_MIN + 0x0013)
#define REGADDR_YXYC_POWER_S (REGADDR_YXYC_MIN + 0x001B)
#define REGADDR_YXYC_FACTOR (REGADDR_YXYC_MIN + 0x0023)
#define REGADDR_YXYC_FREQUENCE (REGADDR_YXYC_MIN + 0x0027)
#define REGADDR_YXYC_ENERGY_P (REGADDR_YXYC_MIN + 0x0030)
#define REGADDR_YXYC_ENERGY_Q (REGADDR_YXYC_MIN + 0x0040)

//遥控
#define REGADDR_YKCMD_MIN 0x0300  //范围
#define REGADDR_YKCMD_MAX 0x0300

#define REGADDR_YKCMD_DO1 REGADDR_YKCMD_MIN


//SOE记录
#define SOE_REGNUM 5 
#define SOE_MAXCOUNT 50

#define REGADDR_SOE_MIN 0x0400  //范围
#define REGADDR_SOE_MAX (REGADDR_SOE_MIN + SOE_REGNUM * (SOE_MAXCOUNT + 1))

#define REGADDR_SOE_RECORDNUM  (REGADDR_SOE_MIN)
#define REGADDR_SOE_CURRENT (REGADDR_SOE_MIN + 0x0001)
#define REGADDR_SOE_DATA  (REGADDR_SOE_MIN + SOE_REGNUM + 0x0001)


//遥控记录
#define YKRECORD_REGNUM 6
#define YKRECORD_MAXCOUNT 20

#define REGADDR_YKRECORD_MIN 0x0900  //范围
#define REGADDR_YKRECORD_MAX (REGADDR_YKRECORD_MIN + YKRECORD_REGNUM * YKRECORD_MAXCOUNT)

#define REGADDR_YKRECORD_RECORDNUM  REGADDR_YKRECORD_MIN
#define REGADDR_YKRECORD_DATA  (REGADDR_YKRECORD_MIN + 0x0001)


//事件记录
#define EVENTRECORD_REGNUM 11
#define EVENTRECORD_MAXCOUNT 20

#define REGADDR_EVENTRECORD_MIN 0x0B00  //范围
#define REGADDR_EVENTRECORD_MAX (REGADDR_EVENTRECORD_MIN + EVENTRECORD_REGNUM * EVENTRECORD_MAXCOUNT)

#define REGADDR_EVENTRECORD_RECORDNUM  REGADDR_EVENTRECORD_MIN
#define REGADDR_EVENTRECORD_DATA  (REGADDR_EVENTRECORD_MIN + 0x0001)


//小时冻结
#define HOURFREEZE_REGNUM 20
#define HOURFREEZE_MAXCOUNT 50

#define REGADDR_HOURFREEZE_MIN 0x1000  //范围
#define REGADDR_HOURFREEZE_MAX (REGADDR_HOURFREEZE_MIN + HOURFREEZE_REGNUM * HOURFREEZE_MAXCOUNT)

#define REGADDR_HOURFREEZE_RECORDNUM  REGADDR_HOURFREEZE_MIN
#define REGADDR_HOURFREEZE_DATA  (REGADDR_HOURFREEZE_MIN + 0x0001)


//厂内参数
#define REGADDR_FACTORYPARA_MIN 0x0200  //范围
#define REGADDR_FACTORYPARA_MAX 0x020D

#define REGADDR_PARA_UMAX  REGADDR_FACTORYPARA_MIN 
#define REGADDR_PARA_IMAX  (REGADDR_FACTORYPARA_MIN + 0x0001)
#define REGADDR_FACTORYPARA_COEFF  (REGADDR_FACTORYPARA_MIN + 0x0008)


//厂内遥控
#define REGADDR_FACTORYYKCMD_MIN 0x0280  //范围
#define REGADDR_FACTORYYKCMD_MAX 0x0286

#define REGADDR_FACTORYYKCMD_FACTORYMODE  REGADDR_FACTORYYKCMD_MIN
#define REGADDR_FACTORYYKCMD_INIT_ALL  (REGADDR_FACTORYYKCMD_MIN + 0x0001)
#define REGADDR_FACTORYYKCMD_INIT_PARA  (REGADDR_FACTORYYKCMD_MIN + 0x0002)
#define REGADDR_FACTORYYKCMD_INIT_HISTORY  (REGADDR_FACTORYYKCMD_MIN + 0x0003)
#define REGADDR_FACTORYYKCMD_AUTOCALIBRATE (REGADDR_FACTORYYKCMD_MIN + 0x0004)
#define REGADDR_FACTORYYKCMD_RS485PRINT (REGADDR_FACTORYYKCMD_MIN + 0x0005)
#define REGADDR_FACTORYYKCMD_COEFF (REGADDR_FACTORYYKCMD_MIN + 0x0006)



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern Uint16 Modbus_GetData_Uint16(Uint8 *pDest);
extern void Modbus_PutData_Uint16(const Uint16 Data, Uint8 * const pDest);

extern Uint32 Modbus_FindValidFrameFromBuf(Uint8 *buf, Uint32 buflen, Uint16 slaveaddr, Uint8 *validframe, Uint32 *framelen);
extern Uint8 Modbus_FindValidFrame(CRingBuff *pRingBuff, Uint8 slaveaddr, Uint8 *validframe, Uint32 *framelen);
extern Uint8 Modbus_CheckFrameValid(Uint8 *buf, Uint32 buflen, Uint8 slaveaddr);
extern void Modbus_Process(Uint8 *rxbuf, Uint32 rxlen, Uint8 *responsebuf, Uint32 *responselen);



#endif

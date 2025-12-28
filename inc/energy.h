#ifndef _ENERGY_H
#define _ENERGY_H


#include "datatype.h"


#define ENERGY_INTERVAL 50  //计算电量的时间间隔，单位ms
#define ENERGY_SAVEINTERVAL 1800 //电量保存间隔时间，单位s


//电能结构体
#define DATACRCLENGTH 4   //校验数据长度
typedef struct
{
    float ZX_PEnergySum; //总正向有功电能
    float ZX_PEnergyA; //A相正向有功电能
    float ZX_PEnergyB; //B相正向有功电能
    float ZX_PEnergyC; //C相正向有功电能
    
    float FX_PEnergySum; //总反向有功电能
    float FX_PEnergyA; //A相反向有功电能V
    float FX_PEnergyB; //B相反向有功电能
    float FX_PEnergyC; //C相反向有功电能
    
    float ZX_QEnergySum; //总正向无功电能
    float ZX_QEnergyA; //A相正向无功电能
    float ZX_QEnergyB; //B相正向无功电能
    float ZX_QEnergyC; //C相正向无功电能
    
    float FX_QEnergySum; //总反向无功电能
    float FX_QEnergyA; //A相反向无功电能
    float FX_QEnergyB; //B相反向无功电能
    float FX_QEnergyC; //C相反向无功电能
    
    Uint32 DataCRC;    //2字节的累加和校验
}EnergyStructType;


typedef struct
{
    Uint32 ZX_PEnergySum;
    Uint32 ZX_PEnergyA;
    Uint32 ZX_PEnergyB;
    Uint32 ZX_PEnergyC;
    
    Uint32 FX_PEnergySum;
    Uint32 FX_PEnergyA;
    Uint32 FX_PEnergyB;
    Uint32 FX_PEnergyC;
    
    Uint32 ZX_QEnergySum;
    Uint32 ZX_QEnergyA;
    Uint32 ZX_QEnergyB;
    Uint32 ZX_QEnergyC;
    
    Uint32 FX_QEnergySum;
    Uint32 FX_QEnergyA;
    Uint32 FX_QEnergyB;
    Uint32 FX_QEnergyC;
}EnergyStuctUint32;


//时间计时结构体
typedef struct
{  
    Uint32 EnergySaveDelay_sec;  //电能保存计时
    Uint32 CalcEnergyDelay_ms; //计算电能计时

}EnergyTimeCountStruct;





//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void CalculateEnergyProcess(void);
extern void SaveEnergyDataProc(void);
extern void PowerOnEnergyInit(void);
extern void ClearAllEnergy(void);
extern void GetEnergyDataKwh100(EnergyStuctUint32 *energy);




#endif

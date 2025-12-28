#ifndef _AUTOCALIBRATE_H
#define _AUTOCALIBRATE_H


#include "datatype.h"

#define AUTOCALIBRATE_TIMES 5//次数

#define AUTOCALIBRATE_U 220 //校准电压 V
#define AUTOCALIBRATE_I 10 //校准电流 A

#define AUTOCALIBRATE_U_VALIDMIN 150
#define AUTOCALIBRATE_I_VALIDMIN 7

//范围
#define COEFF_U_MIN 5000 
#define COEFF_U_MAX 25000

#define COEFF_I_MIN 5000
#define COEFF_I_MAX 25000


//自动校准数据结构体
typedef struct
{
    Uint8 CalibrateFlag; //校准标志  0-不需要校准   1-执行校准
    Uint8 Sum_Count; //次数
    
    Uint32 Sum_Ua;
    Uint32 Sum_Ub;
    Uint32 Sum_Uc;
    Uint32 Sum_Iap;
    Uint32 Sum_Ibp;
    Uint32 Sum_Icp;    
}AutoCalibrateStruct;



//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void AutoCalibrateCoeff(void);



#endif

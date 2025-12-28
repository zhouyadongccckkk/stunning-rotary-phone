#include "autocalibrate.h"
#include "parameter.h"
#include "instantaneous.h"

//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志
extern FloatAllYcUnionType     	FloatAllYcVal2;



//************************************************************//
//全局变量定义
//************************************************************//
AutoCalibrateStruct g_AutoCalibrate;




/**********************************************************************
//函数名称： AutoCalibrateCoeff
//函数功能： 自动校准系数
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void AutoCalibrateCoeff(void)
{
    if(g_AutoCalibrate.CalibrateFlag != 0)
    {
        if(FloatAllYcVal2.Item.Ua > AUTOCALIBRATE_U_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Ua += AUTOCALIBRATE_U * g_AllParameter.CoeffPara.CoeffUa / FloatAllYcVal2.Item.Ua;
        }
        
        if(FloatAllYcVal2.Item.Ub > AUTOCALIBRATE_U_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Ub += AUTOCALIBRATE_U * g_AllParameter.CoeffPara.CoeffUb / FloatAllYcVal2.Item.Ub;
        }
        
        if(FloatAllYcVal2.Item.Uc > AUTOCALIBRATE_U_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Uc += AUTOCALIBRATE_U * g_AllParameter.CoeffPara.CoeffUc / FloatAllYcVal2.Item.Uc;
        }
        
        if(FloatAllYcVal2.Item.Iap > AUTOCALIBRATE_I_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Iap += AUTOCALIBRATE_I * g_AllParameter.CoeffPara.CoeffIa / FloatAllYcVal2.Item.Iap;
        }
        
        if(FloatAllYcVal2.Item.Ibp > AUTOCALIBRATE_I_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Ibp += AUTOCALIBRATE_I * g_AllParameter.CoeffPara.CoeffIb / FloatAllYcVal2.Item.Ibp;
        }
        
        if(FloatAllYcVal2.Item.Icp > AUTOCALIBRATE_I_VALIDMIN)
        {
            g_AutoCalibrate.Sum_Icp += AUTOCALIBRATE_I * g_AllParameter.CoeffPara.CoeffIc / FloatAllYcVal2.Item.Icp;
        }
        
        g_AutoCalibrate.Sum_Count++;
        
        if(g_AutoCalibrate.Sum_Count >= AUTOCALIBRATE_TIMES)
        {
            g_AutoCalibrate.Sum_Ua /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Ua > COEFF_U_MAX) || (g_AutoCalibrate.Sum_Ua < COEFF_U_MIN))
            {
                g_AutoCalibrate.Sum_Ua = g_AllParameter.CoeffPara.CoeffUa;
            }
            
            g_AutoCalibrate.Sum_Ub /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Ub > COEFF_U_MAX) || (g_AutoCalibrate.Sum_Ub < COEFF_U_MIN))
            {
                g_AutoCalibrate.Sum_Ub = g_AllParameter.CoeffPara.CoeffUb;
            }
            
            g_AutoCalibrate.Sum_Uc /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Uc > COEFF_U_MAX) || (g_AutoCalibrate.Sum_Uc < COEFF_U_MIN))
            {
                g_AutoCalibrate.Sum_Uc = g_AllParameter.CoeffPara.CoeffUc;
            }
            
            g_AutoCalibrate.Sum_Iap /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Iap > COEFF_I_MAX) || (g_AutoCalibrate.Sum_Iap < COEFF_I_MIN))
            {
                g_AutoCalibrate.Sum_Iap = g_AllParameter.CoeffPara.CoeffIa;
            }
            
            g_AutoCalibrate.Sum_Ibp /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Ibp > COEFF_I_MAX) || (g_AutoCalibrate.Sum_Ibp < COEFF_I_MIN))
            {
                g_AutoCalibrate.Sum_Ibp = g_AllParameter.CoeffPara.CoeffIb;
            }
            
            g_AutoCalibrate.Sum_Icp /= AUTOCALIBRATE_TIMES;
            if((g_AutoCalibrate.Sum_Icp > COEFF_I_MAX) || (g_AutoCalibrate.Sum_Icp < COEFF_I_MIN))
            {
                g_AutoCalibrate.Sum_Icp = g_AllParameter.CoeffPara.CoeffIc;
            }
            
            g_AllParameter.CoeffPara.CoeffUa = g_AutoCalibrate.Sum_Ua;
            g_AllParameter.CoeffPara.CoeffUb = g_AutoCalibrate.Sum_Ub;
            g_AllParameter.CoeffPara.CoeffUc = g_AutoCalibrate.Sum_Uc;
            g_AllParameter.CoeffPara.CoeffIa = g_AutoCalibrate.Sum_Iap;
            g_AllParameter.CoeffPara.CoeffIb = g_AutoCalibrate.Sum_Ibp;
            g_AllParameter.CoeffPara.CoeffIc = g_AutoCalibrate.Sum_Icp;
            
            g_ParaChangeFlag.CoeffPara = TRUE;
            Para_SaveCoeffPara();
            
            //清掉数据，下一次校准重新开始记录数据
            g_AutoCalibrate.CalibrateFlag = 0;
            g_AutoCalibrate.Sum_Count = 0;
            g_AutoCalibrate.Sum_Ua = 0;
            g_AutoCalibrate.Sum_Ub = 0;
            g_AutoCalibrate.Sum_Uc = 0;
            g_AutoCalibrate.Sum_Iap = 0; 
            g_AutoCalibrate.Sum_Ibp = 0;
            g_AutoCalibrate.Sum_Icp = 0;           
        }    
    }
}


#ifndef _INSTANTANEOUS_H
#define _INSTANTANEOUS_H

#include "datatype.h"



#define SAMPLE_RMS_MULTIPLE	   16   		//AD7606是16位，该值=1，现在是10位AD，需要乘16

#define YC_MAX_CODEVALUE	    	32767.0f    //定点遥测最大码值：32767
	
//ADC 64点采样的宏定义 20170618
#define  ADSampleNUM        	64       	//采样点数64 20170618

#define  HARMONICWAVE_NUM     	15       	//FFT要计算的谐波次数

#define  CalcPQAverNum          25  	 	//计算遥测平均值的数组个数


#define PhaseChUnit           	0.475f 	 	//最小的角差单位，即相邻通道的角差

#define  DZQDisturSize      4	     //动作前录波周期数
#define  DZQDisturNUM   ADSampleNUM*DZQDisturSize	    //动作前录波总点数，

#define DC_LOW_VALUE        2027     //20170607增加，直流分量最小值
#define DC_HIGH_VALUE       2067     //20170607增加，直流分量最大值

#define  CalcAdNum            6 


//是否计算实部和虚部和的宏定义
#define calcfunYes   1			//计算基波实部和虚部和
#define calcfunNo    0			//不计算基波实部和虚部和
#define calchar2Yes  1			//计算2次谐波实部和虚部和
#define calchar2No   0			//不计算2次谐波实部和虚部和
#define calchar5Yes  1			//计算5次谐波实部和虚部和
#define calchar5No   0			//不计算5次谐波实部和虚部和


#define PI 3.1415926535897931159979634685441851615905761718750f  /* double */
#define Sprt3 1.7320508075688772935274463415059f  /* double */
#define ANGLE_COEFFICIENT 	  91.019444444444444444444444444444f  //1°对应的码值(32767/360)



//--------------模拟量通道采样部分结构定义-----------------
typedef struct  AnalogSampleStruct 
{ 
    Uint16    SamplingCounter ;//采集次数
    Uint16    SamplingFullFlag;//采集数据达到运算要求   
  
    int16     data[DZQDisturNUM];//保存AD转换后的采样数据，该空间循环使用，如果存满4周波，当需要导出时先将指针后至数组结束的采样点导出，再把0至指针点导出
    int64     RealSum;			//保存DFT实部基波累加和sv03001
    int64	  ImageSum;			//保存DFT虚部基波累加和 sv03001
    int32     RealSum_2;		//保存DFT实部二次谐波累加和
    int32	  ImageSum_2;		//保存DFT虚部二次谐波累加和 
    int32     RealSum_5;		//保存DFT实部五次谐波累加和
    int32	  ImageSum_5;		//保存DFT虚部五次谐波累加和
   
    int16     DCdata[ADSampleNUM]; //保存AD转换数据
    int16     DC;					//直流分量
    int32     DCSum;				//直流分量累加和
    Uint32    SprtSum;  			//32点均方根的各点平方和
	Uint32    SprtSum_16;  			//16点均方根的各点平方和
	float     RMS_16;        		//该通道16点的均方根计算结果
   
}AnalogSampleStructType;

//--------------计算功率时使用的模拟量通道采样部分结构定义-----------------

typedef struct  AnalogSampleFloatBufStruct 
{ 
    float     Sampledata[ADSampleNUM];  //电压电流当前采样点前的最新的一个周波的采样点
    float     DCdata[ADSampleNUM];      //保存直流分量   
}AnalogSampleFloatBufStructType;        //为FFT计算功率准备



//--------------来自模拟采样的实时YC值结构定义-----------------
typedef struct  IntRealAnalogYcStruct    
{
	Uint16		Ua;		    //A相电压      1
	Uint16		Ub;		    //B相电压      2
	Uint16		Uc;		    //C相电压      3
	Uint16		Uab;		//AB线电压     4      
   	Uint16		Ubc;		//BC线电压     5 两元件CB线电压
	Uint16		Uca;		//CA线电压     6
   	Uint16 		WU0;		//外接零序电压 7
	Uint16 		ZCU0;		//自产零序电压 8
	
	Uint16		Iap;		//a相保护电流  9       
   	Uint16		Ibp;		//b相保护电流  10
   	Uint16		Icp;		//c相保护电流  11       
   	Uint16		I0;		    //零序电流     12

	Uint16    	Freq; 	 	//电网频率     16
	
	Uint16		Ia_2;		//a相差流2次谐波幅值      
   	Uint16		Ib_2;		//b相差流2次谐波幅值    
   	Uint16		Ic_2;		//c相差流2次谐波幅值   
	
	Uint16		IBLa_2;		//a相差流2次谐波比例       
   	Uint16		IBLb_2;		//b相差流2次谐波比例  
   	Uint16		IBLc_2;		//c相差流2次谐波比例 
	
	Uint16     IpMax;		//保护电流最大值 21
	Uint16     IpMin;		//保护电流最小值 22	
	Uint16     ULMax;		//线电压最大值   23
	Uint16     ULMin;		//线电压最小值   24	
	  
	Uint16     IpMaxClass;	//保护电流最大值点号 25
	Uint16     IpMinClass;	//保护电流最小值点号 26
	Uint16     ULMaxClass;	//线电压最大值点号   27
	Uint16     ULMinClass;	//线电压最小值点号   28
	
	Uint16	   IBL_2Max;		//二次谐波比例最大值 
	Uint16	   I_2Max;		   //二次谐波幅值最大
	
}IntRealAnalogYcStructType;

//--------------来自模拟采样的实时YC值结构定义-----------------
typedef struct  FloatRealAnalogYcStruct    
{	
	float		Ua;		    //A相电压      1
	float		Ub;		    //B相电压      2
	float		Uc;		    //C相电压      3
	float		Uab;		//AB线电压     4      
   	float		Ubc;		//BC线电压     5 两元件CB线电压 
	float		Uca;		//CA线电压     6
   	float 		WU0;		//外接零序电压 7
	float 		ZCU0;		//自产零序电压 8
	
	float		Iap;		//a相保护电流  9       
   	float		Ibp;		//b相保护电流  10
   	float		Icp;		//c相保护电流  11       
   	float		I0;		    //零序电流     12
	
	float    	Freq; 	 	//电网频率     16

	
	float		Ia_2;		//a相2次谐波幅值      
   	float		Ib_2;		//b相2次谐波幅值    
   	float		Ic_2;		//c相2次谐波幅值   
	
	float		IBLa_2;		//a相2次谐波比例       
   	float		IBLb_2;		//b相2次谐波比例  
   	float		IBLc_2;		//c相2次谐波比例 
	
}FloatRealAnalogYcStructType;

//---------------------定点全YC值结构定义----------------------
//注意：计算变化遥测时，电流、电压、频率、温度用K1，功率用K2，相位用K2*4，cos用K2*8
struct  IntAllYcStruct
{	
	Uint16		Uab;		//AB线电压     
	Uint16		Uca;		//CA线电压    	
   	Uint16		Ubc;		//BC线电压     
   	Uint16 		WU0;		//外接零序电压 
    
    Uint16		Ua;		    //A相电压      
	Uint16		Ub;		    //B相电压     
	Uint16		Uc;		    //C相电压     
	Uint16 		ZCU0;		//自产零序电压 
	
	Uint16		Iap;		//A相保护电流      
   	Uint16		Ibp;		//B相保护电流 
   	Uint16		Icp;		//C相保护电流      
   	Uint16		I0;		    //零序电流     
	
   	int16    	Ps;			//总有功功率   
	int16    	Qs;			//总无功功率   
	int16    	Ss;			//总视在功率 
    
	int16    	Cos;		//功率因数    
	
	Uint16    	Freq; 	 	//电网频率     
	Uint16 		Udc1;		//直流电压1    
	Uint16 		Udc2;		//直流电压2   
	
	int16    	Pa;			//A相有功功率  
	int16    	Pb;			//B相有功功率 
	int16    	Pc;			//C相有功功率  
	
	int16    	Qa;			//A相无功功率 
	int16    	Qb;			//B相无功功率  
	int16    	Qc;			//C相无功功率  
	  
	Uint16    	angleUaIa;  //Ua和Ia相角   
	Uint16    	angleUbIb;  //Ub和Ib相角   
	Uint16    	angleUcIc;  //Uc和Ic相角   
	Uint16    	angleU0I0;  //U0和I0相角   	

};
typedef union  IntAllYcUnion
{
    struct IntAllYcStruct  Item;
}IntAllYcUnionType;

//---------------------浮点一次全YC值结构定义----------------------
struct  FloatAllYcStruct
{
	float		Uab;		//AB线电压   
	float		Uca;		//CA线电压     
   	float		Ubc;		//BC线电压     
   	float 		WU0;		//外接零序电压 

	float		Ua;		    //A相电压      
	float		Ub;		    //B相电压      
	float		Uc;		    //C相电压      
	float 		ZCU0;		//自产零序电压 
	
	float		Iap;		//A相保护电流        
   	float		Ibp;		//B相保护电流  
   	float		Icp;		//C相保护电流         
   	float		I0;		    //零序电流     
	
   	float    	Ps;			//总有功功率   
	float    	Qs;			//总无功功率   
	float    	Ss;			//总视在功率  
    
	float    	Cos;		//功率因数    
    float       Cosa;
    float       Cosb;
    float       Cosc;
	
	float    	Freq; 	 	//电网频率     
	
	float    	Pa;			//A相有功功率  
	float    	Pb;			//B相有功功率  
	float    	Pc;			//C相有功功率  
	
	float    	Qa;			//A相无功功率  
	float    	Qb;			//B相无功功率  
	float    	Qc;			//C相无功功率  
    
    float       Sa;         //视在功率
    float       Sb;
    float       Sc;
	  
	float    	angleUaIa;  //Ua和Ia相角   
	float    	angleUbIb;  //Ub和Ib相角   
	float    	angleUcIc;  //Uc和Ic相角   
	float    	angleU0I0;  //U0和I0相角   	
	
};
typedef union  FloatAllYcUnion
{
    struct FloatAllYcStruct  Item;
}FloatAllYcUnionType;



typedef struct  CalcYCDataStruct
{ 	
	Uint16 	  TotalAverageCount;		//计算总次数，
	Uint16 	  CutCount;					//遥测平均次数中去掉的最大和最小的个数
	
	Uint8 	  CalcFlag;					//计算全遥测标志	
	Uint16 	  SampCount;				//采集次数，
	Uint16 	  CalcCount;				//计算次数，
	
	float     Ua[CalcPQAverNum];   
	float     Ub[CalcPQAverNum];   
	float     Uc[CalcPQAverNum];
	float     Uab[CalcPQAverNum];  
	float     Ubc[CalcPQAverNum];  
	float     Uca[CalcPQAverNum];  	
	float     WU0[CalcPQAverNum];  		//外接3U0
	//float   ZCU0[CalcPQAverNum]; 		//自产3U0
	
	float     Iap[CalcPQAverNum];  
	float     Ibp[CalcPQAverNum];  
	float     Icp[CalcPQAverNum];  
	float     I0[CalcPQAverNum];  

	
	float     Pa[CalcPQAverNum];
	float     Pb[CalcPQAverNum];
	float     Pc[CalcPQAverNum]; 
	float     Ps[CalcPQAverNum]; 
	
	float     Qa[CalcPQAverNum];
	float     Qb[CalcPQAverNum];
	float     Qc[CalcPQAverNum]; 
	float     Qs[CalcPQAverNum];
	
	float	  phase_UaIa[CalcPQAverNum];
   	float	  phase_UbIb[CalcPQAverNum];
	float	  phase_UcIc[CalcPQAverNum];
	float	  phase_U0I0[CalcPQAverNum];
				
}CalcYCDataStructType;


//零漂限值结构定义
typedef struct  LPValStruct
{ 
	float	IxpLP;
	float	I0LP;
	float	UxLP;
	float	U0LP;
}LPValStructType;


//-------------------补偿系数，结构定义，20170816最终确定-------------------------
typedef struct CoeffStruct
{	
	float 	Ua;   	//三元件电压，两元件电压用Ua和Uc
	float 	Ub;
	float 	Uc;
	float 	U0;
	
	float 	Iap; 	//电流高端系数
	float 	Ibp;
	float 	Icp;
	float 	I0;	

}CoeffStructType;  



typedef struct 
{	
	float 	MaxSampleValue_Ux;				//线电压互感器满度值
	float 	MaxSampleValue_Ix;				//相电流互感器满度值
}Struct_MaxSampleValue;



//----------------------根据变比和量程配置得到计算浮点全遥测值所需的系数结构体---------------------------
typedef struct KForFloatAllYcStruct
{
	float	Ix;   //保护电流系数      	    	   
	float 	I0;   //零序电流系数  		   	 
	float 	Ux;	  //保护电压系数 
	float 	U0;	  //零序电压系数 
	float 	PQ;   //功率系数              
	float 	Angle;//相角系数        	
	float 	Cos;  //功率因数系数       
	float 	Freq; //频率系数         
	
}KForFloatAllYcStructType;

//----------------------将设定定值转换为码值所需的系数结构体---------------------------
typedef struct KForFixValChangeStruct
{
	float P_Coefficient;
	float Ux_Coefficient;
	float U0_Coefficient;
	float Ix_Coefficient;
	float I0_Coefficient;
	float F_Coefficient;
	float Cos_Coefficient;
	float Angle_Coefficient;
	
}KForFixValChangeStructType;
	




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void AllYcParaPowerOnInit(void);
extern void AnalogCalculate(void);
extern void AllYCHandle(void);
extern FloatAllYcUnionType GetInstantaneousData(void);





#endif

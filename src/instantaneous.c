#include "instantaneous.h"
#include  <stdlib.h>
#include "arm_math.h"
#include "parameter.h"
#include "adc_api.h"


//************************************************************//
//外部全局变量
//************************************************************//
extern AllParamterStruct g_AllParameter; //所有参数
extern ParaChangeFlagStruct g_ParaChangeFlag; //参数修改标志



//************************************************************//
//全局变量定义
//************************************************************//
Uint16 ADC_ConvertedValue[ADChanelNUM];      //DMA缓冲区

AnalogSampleStructType   	AnalogIap,AnalogIbp,AnalogIcp;	//模拟量输入电流采样结构变量定义
AnalogSampleStructType   	AnalogUa,AnalogUb,AnalogUc;//模拟量输入电压采样结构变量定义 

FloatRealAnalogYcStructType FloatRealAnalogVal;  	//来自模拟采样的浮点实时YC值变量定义

CalcYCDataStructType        CalcYCData;       	//计算PQ的数据

FloatAllYcUnionType     	FloatAllYcAnalogVal,FloatAllYcVal2;		//浮点二次全遥测值
IntRealAnalogYcStructType   IntRealAnalogVal;   		//来自模拟采样的定点实时YC值
IntAllYcUnionType        	IntAllYcVal; 	 		//定点全遥测值,全遥测旧值，

LPValStructType             LPVal;        //零漂限值
CoeffStructType          	g_Coeff;      //通道系数，
Struct_MaxSampleValue       g_MaxSampleValue;   //最大满度值
Uint16                      g_CTRatio; //CT变比
KForFloatAllYcStructType    K_ForFloatAllYc;  	//根据变比和量程配置得到计算浮点全遥测值所需的系数

KForFixValChangeStructType  K_ForFixValChange;		//将设定定值转换为码值所需的系数

int32 test_data=0;


const long  sin_1[ADSampleNUM]= {
	   0,    980,   1951,   2903,   
	3827,   4714,   5556,   6344,  
	7071,   7730,   8315,   8819,  
	9239,   9569,   9808,   9952, 
   10000,   9952,   9808,   9569,
	9239,   8819,   8315,   7730,  
	7071,   6344,   5556,   4714,  
	3827,   2903,   1951,    980,
	   0,   -980,  -1951,  -2903,  
   -3827,  -4714,  -5556,  -6344,
   -7071,  -7730,  -8315,  -8819, 
   -9239,  -9569,  -9808,  -9952,
  -10000,  -9952,  -9808,  -9569,  
   -9239,  -8819,  -8315,  -7730,
   -7071,  -6344,  -5556,  -4714,
   -3827,  -2903,  -1951,  -980,
};	
//每行4个，共16行，总计64点
const long  cos_1[ADSampleNUM]= {
	10000,    9952,  9808,    9569,   
	 9239,    8819,  8315,    7730,      
	 7071,    6344,  5556,    4714,    
	 3827,    2903,  1951,    980,    
	    0,    -980, -1951,   -2903,  
	-3827,   -4714, -5556,   -6344,   
	-7071,   -7730, -8315,   -8819,    
	-9239,   -9569, -9808,   -9952,  
   -10000,   -9952, -9808,   -9569, 
	-9239,   -8819, -8315,   -7730,    
	-7071,   -6344, -5556,   -4714,   
	-3827,   -2903, -1951,   -980,  
		0,     980,  1951,    2903, 
	 3827,    4714,  5556,    6344, 
	 7071,    7730,  8315,    8819,    
	 9239,    9569,  9808,    9952,
};

const long sin_2[ADSampleNUM] = {
        0,    1951,    //每行2个，共32行，总计64点
	 3827,    5556,      
	 7071,    8315,       
	 9239,    9808,
	10000,    9808, 
	 9239,    8315,   
	 7071,    5556,  
	 3827,    1951,    
	    0,   -1951,
	-3827,   -5556,
	-7071,   -8315,   
	-9239,   -9808, 
   -10000,   -9808, 
	-9239,   -8315,   
	-7071,   -5556,  
	-3827,   -1951,
        0,    1951,  
	 3827,    5556,     
	 7071,    8315,    
	 9239,    9808,
	10000,    9808,
	 9239,    8315, 
	 7071,    5556, 
	 3827,    1951,   
	    0,   -1951, 
	-3827,   -5556,
	-7071,   -8315,  
	-9239,   -9808,
   -10000,   -9808,
	-9239,   -8315,   
	-7071,   -5556,  
	-3827,   -1951,
};

const long cos_2[ADSampleNUM] = {
	10000,    9808,  //每行2个，共32行，总计64点
	 9239,    8315,  
	 7071,    5556,   
	 3827,    1951,  
	    0,   -1951,
	-3827,   -5556,
	-7071,   -8315,  
	-9239,   -9808,
   -10000,   -9808,
	-9239,   -8315,    
	-7071,   -5556,   
	-3827,   -1951, 
        0,    1951,   
	 3827,    5556,     
	 7071,    8315,     
	 9239,    9808,
	10000,    9808,
	 9239,    8315,
	 7071,    5556, 
	 3827,    1951, 
	    0,   -1951,
	-3827,   -5556,
	-7071,   -8315,  
	-9239,   -9808, 
   -10000,   -9808,
	-9239,   -8315,   
	-7071,   -5556,  
	-3827,   -1951, 
        0,    1951,    
	 3827,    5556,    
	 7071,    8315,    
	 9239,    9808,
};

const long  sin_5[ADSampleNUM]= {
 	   0,   4714,    8315,  9952, 
	9239,   6344,    1951, -2903,
   -7071,  -9569,   -9808, -7730,
   -3827,   980,     5556,  8819,
	
   10000,  8819,     5556,   980,
   -3827, -7730,    -9808, -9569,
   -7071, -2903,     1951,  6344,
	9239,  9952,     8315,  4714, 
	
 	   0, -4714,    -8315,  -9952, 
   -9239, -6344,    -1951,   2903,
    7071,  9569,     9808,   7730,
    3827,  -980,    -5556,  -8819,
	
  -10000, -8819,    -5556,   -980,
    3827,  7730,     9808,   9569,
    7071,  2903,    -1951,   -6344,  
   -9239, -9952,    -8315,   -4714, 
};

const long  cos_5[ADSampleNUM]= {
   10000,   8819,    5556,      980,  
   -3827,  -7730,   -9808,    -9569,  
   -7071,  -2903,    1951,     6344,   
	9239,   9952,    8315,     4714,    
	
 	   0,  -4714,   -8315,    -9952,  
   -9239,  -6344,   -1951,     2903,   
    7071,   9569,    9808,     7730,   
    3827,   -980,   -5556,   -8819,  
	
  -10000,  -8819,   -5556,    -980,   
    3827,   7730,    9808,    9569,   
    7071,   2903,   -1951,   -6344,  
   -9239,  -9952,   -8315,   -4714,   
	
	   0,   4714,    8315,    9952,    
	9239,   6344,    1951,   -2903, 
   -7071,  -9569,   -9808,   -7730,  
   -3827,    980,    5556,    8819,  
};



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float AnalogCalcACSamp(AnalogSampleStructType AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint8 n,Uint16 CoeffXx)
*    功    能: 计算采样点各次波
*    入口说明: 
*    出口返回: 
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void AnalogCalcACSamp(AnalogSampleStructType *AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint8 n,Uint16 CoeffXx)
{
	Uint16  i=0,j=0,k=0; 
	long    m;//,rms;
	
	if(AnalogXx->SamplingFullFlag > 1)  //运行中采集缓存满标志出现错误，将数据清零，重新采集计算
	{
		AnalogXx->SamplingCounter = 0;
		AnalogXx->SamplingFullFlag = 0;
	}
	else if(AnalogXx->SamplingFullFlag == 0)  //采集缓存未满,不能进行计算，直至采集点数达到1周期点数
	{
		k = AnalogXx->SamplingCounter;			//取当前采样点
		
		m = ADC_ConvertedValue[n];	           //DMA转换的当前采样值

        AnalogXx->data[k] = m;		           //将当前采样点的采样值赋值到采样数组中
		
		i= k%ADSampleNUM;                       
 		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  += (( m * cos_1[i]) >> 5);	  	   //基波实部累加和，右移4位是除以16，即DFT计算中的 2/N，N=32
			AnalogXx->ImageSum += (-(( m * sin_1[i]) >> 5));	   //基波虚部累加和	
		}	
		if(calchar2!=0)  //需要计算2次谐波
		{
			AnalogXx->RealSum_2  += (( m * cos_2[i]) >> 5);      //2次谐波实部累加和
			AnalogXx->ImageSum_2 += (-(( m * sin_2[i]) >> 5));   //2次谐波虚部累加和
		}
		if(calchar5!=0)  //需要计算5次谐波
		{
			AnalogXx->RealSum_5  += (( m * cos_5[i]) >> 5);      //5次谐波实部累加和
			AnalogXx->ImageSum_5 += (-(( m * sin_5[i]) >> 5));   //5次谐波虚部累加和
		}
		AnalogXx->SamplingCounter++;
		if(AnalogXx->SamplingCounter >= ADSampleNUM)	//采集点数等于采样点数,置采集缓存满标志
    	{
			AnalogXx->SamplingFullFlag = 1;           //置采集缓存满标志
			AnalogXx->SamplingCounter %= (DZQDisturNUM);  
		}	
	}    
	else if(AnalogXx->SamplingFullFlag == 1)    //采集缓存满，计算有效数据，减去旧的点数，加上新的采集点
	{
		k = AnalogXx->SamplingCounter;			//取当前采样点
		
		if(k>=ADSampleNUM) i=(k-ADSampleNUM);   //因为采样数组存储了多个周波数据，所以需要取出当前点对应的前一个周波的采样点
		else i= (k+(DZQDisturNUM)-ADSampleNUM); 		
		j= k%ADSampleNUM;   //0-31之间的点		
		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  -= ((AnalogXx->data[i] * cos_1[j]) >> 5);   	//实部累加和中减去旧的值，cos为实部
			AnalogXx->ImageSum -= (-((AnalogXx->data[i] * sin_1[j]) >> 5));	//虚部累加和中减去旧的值，右移4位是除以16，即DFT计算中的 2/N，N=32
		}
		if(calchar2!=0)   //需要计算2次谐波
		{
			AnalogXx->RealSum_2  -= ((AnalogXx->data[i] * cos_2[j]) >> 5); 	//累加和中减去旧的值
			AnalogXx->ImageSum_2 -= (-((AnalogXx->data[i] * sin_2[j]) >> 5));
		}
		if(calchar5!=0)   //需要计算5次谐波
		{
			AnalogXx->RealSum_5  -= ((AnalogXx->data[i] * cos_5[j]) >> 5);	//累加和中减去旧的值
			AnalogXx->ImageSum_5 -= (-((AnalogXx->data[i] * sin_5[j]) >> 5));
		}
		m = ADC_ConvertedValue[n];				 //DMA转换的当前采样值
		
		AnalogXx->data[k] = m;
		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  += (( m * cos_1[j]) >> 5);  	 //累加和中加入最新的值
			AnalogXx->ImageSum += (-(( m * sin_1[j]) >> 5));
		}
		if(calchar2!=0)   //需要计算2次谐波
		{	
			AnalogXx->RealSum_2  += (( m * cos_2[j]) >> 5); 	 //累加和中加入最新的值
			AnalogXx->ImageSum_2 += (-(( m * sin_2[j]) >> 5));
		}
		if(calchar5!=0)   //需要计算5次谐波
		{	
			AnalogXx->RealSum_5  += (( m * cos_5[j]) >> 5); 	 //累加和中加入最新的值
			AnalogXx->ImageSum_5 += (-(( m * sin_5[j]) >> 5));
		}
		
		AnalogXx->SamplingCounter++; 
		
		AnalogXx->SamplingCounter %= (DZQDisturNUM);	//计数达到动作前录波总点数后，从0开始
	}
	//return returnval;	
	
	
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float AnalogCalcACCom(AnalogSampleStructType AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint8 n,Uint16 CoeffXx)
*    功    能: 根据采样点计算直流分量、实部和虚部和、均方根值的处理
*    入口说明: 
			   *AnalogXx：模拟量通道首地址的指针
				 calcfun：是否计算基波实部和虚部和：0-不计算，1-计算
				calchar2：是否计算2次谐波实部和虚部和：0-不计算，1-计算
				calchar5：是否计算5次谐波实部和虚部和：0-不计算，1-计算
				       n：该模拟量通道对应的DMA中序号
				 CoeffXx：该模拟量通道的系数
*    出口返回: returnval：该模拟量通道的均方根值
*    另    注: 均方根值=sprt{(N个采样点的平方和)/N}
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float AnalogCalcACCom(AnalogSampleStructType *AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint8 n,Uint16 CoeffXx)
{
	Uint16  i=0,j=0,k=0;    
	int16   temp1=0;
	Uint32  temp2=0;
	long    m;//,rms;
	float   returnval=0.0f,rms; 

	if(AnalogXx->SamplingFullFlag > 1)  //运行中采集缓存满标志出现错误，将数据清零，重新采集计算
	{
		AnalogXx->SamplingCounter = 0;
		AnalogXx->SamplingFullFlag = 0;
	}
	else if(AnalogXx->SamplingFullFlag == 0)  //采集缓存未满,不能进行计算，直至采集点数达到1周期点数
	{
		k = AnalogXx->SamplingCounter;			//取当前采样点
		
		m = ADC_ConvertedValue[n];	           //DMA转换的当前采样值
		
        AnalogXx->data[k] = m;		           //将当前采样点的采样值赋值到采样数组中
		
		i= k%ADSampleNUM;                       
 		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  += (( m * cos_1[i]) >> 5);	  	   //基波实部累加和，右移4位是除以16，即DFT计算中的 2/N，N=32
			AnalogXx->ImageSum += (-(( m * sin_1[i]) >> 5));	   //基波虚部累加和	
		}	
		if(calchar2!=0)  //需要计算2次谐波
		{
			AnalogXx->RealSum_2  += (( m * cos_2[i]) >> 5);      //2次谐波实部累加和
			AnalogXx->ImageSum_2 += (-(( m * sin_2[i]) >> 5));   //2次谐波虚部累加和
		}
		if(calchar5!=0)  //需要计算5次谐波
		{
			AnalogXx->RealSum_5  += (( m * cos_5[i]) >> 5);      //5次谐波实部累加和
			AnalogXx->ImageSum_5 += (-(( m * sin_5[i]) >> 5));   //5次谐波虚部累加和
		}
		AnalogXx->SamplingCounter++;
		if(AnalogXx->SamplingCounter >= ADSampleNUM)	//采集点数等于采样点数,置采集缓存满标志
    	{
			for(i=0;i<ADSampleNUM;i++)
		    {
				AnalogXx->DCSum += AnalogXx->data[i];     //采够一周波，计算直流分量累加和
		    }
			AnalogXx->DC = AnalogXx->DCSum >>CalcAdNum; //计算直流分量，累加和除以采样点数右移5位>>5是为了除以32，32点采样，因为是整型，所以可以用移位操作
			//AnalogXx->DC = AnalogXx->DCSum / ADSampleNUM; //20170618,计算直流分量，累加和除以采样点数，使用宏定义，方便采样点数升级
			
			if(((AnalogXx->DC) < DC_LOW_VALUE) || ((AnalogXx->DC) > DC_HIGH_VALUE))  //20170607增加，DC直流分量超过一定范围，就赋值为2047
			{
				AnalogXx->DC = 2047;  //DC直流分量超过一定范围，就赋值为2047
				//AnalogXx->DCSum =2047 * ADSampleNUM;  //20170613,DC直流分量赋值为2047,直流分量之和赋值为2047*32
				//20160614，在直流累加和中减去m，再加上校正值，会出现施加电流的瞬间，直流分量计算的不对，之后就会2067和2027交替出现，导致电流撤去，还有0.050-0.120的电流存在
			}
			
			for(i=0;i<ADSampleNUM;i++)
		    {
				AnalogXx->DCdata[i] = AnalogXx->DC;       //采够一周波，将直流分量赋值给数组
		    }
				
			for(i=0;i<ADSampleNUM;i++)
		    {
				temp1 = (AnalogXx->data[i]-AnalogXx->DCdata[i]);	                
				temp2=abs(temp1);
				AnalogXx->SprtSum += temp2 * temp2;          //采够一周波，计算平方和
		    }
			/* for( i=0;i<ADSampleNUM;i=(i+2) )   //20170609 16个点的均方根平方和计算
		    {
				temp1 = (AnalogXx->data[i]-AnalogXx->DCdata[i]);	                
				temp2=abs(temp1);
				AnalogXx->SprtSum_16 += temp2 * temp2;          //采够一周波，计算16点的平方和
		    }*/
			
			AnalogXx->SamplingFullFlag = 1;           //置采集缓存满标志
			AnalogXx->SamplingCounter %= (DZQDisturNUM);  
		}	
	}    
	else if(AnalogXx->SamplingFullFlag == 1)    //采集缓存满，计算有效数据，减去旧的点数，加上新的采集点
	{
		k = AnalogXx->SamplingCounter;			//取当前采样点
		
		if(k>=ADSampleNUM) i=(k-ADSampleNUM);   //因为采样数组存储了多个周波数据，所以需要取出当前点对应的前一个周波的采样点
		else i= (k+(DZQDisturNUM)-ADSampleNUM); 		
		j= k%ADSampleNUM;   //0-31之间的点
		
		AnalogXx->DCSum -= AnalogXx->data[i];	//直流分量累加和减去旧值
    	
		temp1 = (AnalogXx->data[i]-AnalogXx->DCdata[j]);	                
		temp2=abs(temp1);
		test_data= AnalogXx->SprtSum - temp2 * temp2;
		AnalogXx->SprtSum=abs(test_data);		        //32个采样点平方和减去旧值
		
		/*if((j%2)==0)  //当前点是2的倍数，20170609
		{
			test_data= AnalogXx->SprtSum_16 - temp2 * temp2;
			AnalogXx->SprtSum_16=abs(test_data);		        //16个采样点平方和减去旧值
		}*/
		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  -= ((AnalogXx->data[i] * cos_1[j]) >> 5);   	//实部累加和中减去旧的值，cos为实部
			AnalogXx->ImageSum -= (-((AnalogXx->data[i] * sin_1[j]) >> 5));	//虚部累加和中减去旧的值，右移4位是除以16，即DFT计算中的 2/N，N=32
		}
		if(calchar2!=0)   //需要计算2次谐波
		{
			AnalogXx->RealSum_2  -= ((AnalogXx->data[i] * cos_2[j]) >> 5); 	//累加和中减去旧的值
			AnalogXx->ImageSum_2 -= (-((AnalogXx->data[i] * sin_2[j]) >> 5));
		}
		if(calchar5!=0)   //需要计算5次谐波
		{
			AnalogXx->RealSum_5  -= ((AnalogXx->data[i] * cos_5[j]) >> 5);	//累加和中减去旧的值
			AnalogXx->ImageSum_5 -= (-((AnalogXx->data[i] * sin_5[j]) >> 5));
		}
		m = ADC_ConvertedValue[n];				 //DMA转换的当前采样值
		
		AnalogXx->data[k] = m;
		
		AnalogXx->DCSum += m;	                   //直流分量累加和加上新值
    	AnalogXx->DCdata[j] = AnalogXx->DCSum >>CalcAdNum; //计算直流分量，累加和除以采样点数，右移5位>>5是为了除以32，32点采样，因为是整型，所以可以用移位操作
		//AnalogXx->DCdata[j] = (AnalogXx->DCSum / ADSampleNUM); //20170618,计算直流分量，累加和除以采样点数，，使用宏定义，方便采样点数升级
		
		if(((AnalogXx->DCdata[j]) < DC_LOW_VALUE) || ((AnalogXx->DCdata[j]) > DC_HIGH_VALUE))  //20170607增加，DC直流分量超过一定范围，就赋值为2047
		{
			//20170612，只执行这一句时，上电采到的第一周波的采样点偏大3-5个码值
			//AnalogXx->DCdata[j] = 2047;  //DC直流分量超过一定范围，就赋值为2047，只执行这一句时，上电采到的第一周波的采样点偏大3-5个码值，在2059左右
						
			//20170612，执行上面一句和下面两句时，上电采到的第一周波的采样点不会偏大，在2053左右
			//if(j==0) temp1 =0.0f; //直流分量超出范围，取前一个点的直流分量，当前点是0，
			//else temp1 =1.0f;  //直流分量超出范围，取前一个点的直流分量

			//20170612，执行下面两句时，上电采到的第一周波的采样点不会偏大，在2053左右
			//AnalogXx->DCSum -= m;	                   //新计算出的直流分量超出范围，将直流分量累加和减去刚才的新值
			
			if(j==0) AnalogXx->DCdata[j]=AnalogXx->DCdata[ADSampleNUM-1]; //直流分量超出范围，取前一个点的直流分量，当前点是0，
			else AnalogXx->DCdata[j]=AnalogXx->DCdata[j-1];    //直流分量超出范围，取前一个点的直流分量

			//AnalogXx->DCSum += AnalogXx->DCdata[j];	           //新计算出的直流分量超出范围，将直流分量累加和减去刚才的新值，再加上新校正的值
			//20160614，在直流累加和中减去m，再加上校正值，会出现施加电流的瞬间，直流分量计算的不对，之后就会2067和2027交替出现，导致电流撤去，还有0.050-0.120的电流存在
		}		
		temp1 = (m-(AnalogXx->DCdata[j]));	                
		temp2=abs(temp1);
		AnalogXx->SprtSum += temp2 * temp2;		   //采样点的平方和加上新值
		
		//rms =(__sqrtf(AnalogXx->SprtSum>>5));	   //__sqrtf是浮点运算单元的开方，均方根计算有效值,右移5位>>5是为了除以32，32点采样，因为是整型，所以可以用移位操作
		//rms = rms<<4;                        	   //<<4左移4位，是将12位AD值转换为16位的
		//rms =(__sqrtf(AnalogXx->SprtSum*8.0f));	//(AnalogXx->SprtSum)*8再开方 等效于 sqrtf(SprtSum/32）*16
		rms =(sqrtf(AnalogXx->SprtSum / ADSampleNUM))*16.0f;	//20170618, sqrtf(SprtSum/ADSampleNUM）*16 ，*16是为了转换到32767满度值，使用宏定义，方便采样点数升级
		//returnval = rms * CoeffXx/10000.0f;
		returnval = rms * CoeffXx*0.0001f;//sv03001
		/*if((j%2)==0)  //当前点是2的倍数，20170609
		{
			AnalogXx->SprtSum_16 += temp2 * temp2;     //16个采样点平方和加上新值
			//rms =(__sqrtf(AnalogXx->SprtSum_16*16.0f));	 //(AnalogXx->SprtSum)*8再开方 等效于 sqrtf(SprtSum/16）*16
			rms =(__sqrtf(AnalogXx->SprtSum_16 / (ADSampleNUM/2)))*16.0f;	//20170618, sqrtf(SprtSum/(ADSampleNUM/2)）*16 ，*16是为了转换到32767满度值，使用宏定义，方便采样点数升级

			AnalogXx->RMS_16 = rms * CoeffXx/10000.0f; //8个采样点的均方根
		}*/
		
		if(calcfun!=0)   //需要计算基波
		{
			AnalogXx->RealSum  += (( m * cos_1[j]) >> 5);  	 //累加和中加入最新的值
			AnalogXx->ImageSum += (-(( m * sin_1[j]) >> 5));
		}
		if(calchar2!=0)   //需要计算2次谐波
		{	
			AnalogXx->RealSum_2  += (( m * cos_2[j]) >> 5); 	 //累加和中加入最新的值
			AnalogXx->ImageSum_2 += (-(( m * sin_2[j]) >> 5));
		}
		if(calchar5!=0)   //需要计算5次谐波
		{	
			AnalogXx->RealSum_5  += (( m * cos_5[j]) >> 5); 	 //累加和中加入最新的值
			AnalogXx->ImageSum_5 += (-(( m * sin_5[j]) >> 5));
		}
		
		AnalogXx->SamplingCounter++;      
		AnalogXx->SamplingCounter %= (DZQDisturNUM);	//计数达到动作前录波总点数后，从0开始
	}
	return returnval;	
}




/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void AnalogCalcACCom_HalfSampleNum(AnalogSampleStructType *AnalogXx,Uint16 CoeffXx)
*    功    能: 根据一半的采样点计算均方根值
*    入口说明: 
			   *AnalogXx：模拟量通道首地址的指针
				 CoeffXx：该模拟量通道的系数
*    出口返回: 无
*    另    注: 均方根值=sprt{(N个采样点的平方和)/N}
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void AnalogCalcACCom_HalfSampleNum(AnalogSampleStructType *AnalogXx,Uint16 CoeffXx)
{
	Uint16  i=0,k=0;    //j=0,
	int16   temp2=0;
	float   rms=0.0f; 
	float   temp_float=0.0f;
	
	if(AnalogXx->SamplingFullFlag == 1)    							//采集缓存满，计算有效数据，减去旧的点数，加上新的采集点
	{
		if((AnalogXx->SamplingCounter)==0) k = ((ADSampleNUM)-1);  	//因为采样处理中，是最后将采样点加1的，所以实际采样点是当前采样点-1 20170922
		else k = AnalogXx->SamplingCounter-1;						//取当前采样点
				
		AnalogXx->SprtSum_16=0;  									//16点的平方和清0
		for(i=0; i<(ADSampleNUM/2); i++)        					//16个点
		{			
			temp2 = (AnalogXx->data[k]);
			AnalogXx->SprtSum_16 += temp2 * temp2;          		//计算当前点开始的前面16点的平方和
			
			if(k>=2) k=k-2;
			else k=(k+(ADSampleNUM)-2); 							//取采样点的序号 20170922			
		}
		//rms = (__sqrtf(AnalogXx->SprtSum_16 / (ADSampleNUM/2)))*SAMPLE_RMS_MULTIPLE;	//20171214, sqrtf(SprtSum/(ADSampleNUM/2)）*4 ，*4是为了转换到32767满度值，使用宏定义，方便采样芯片位数更换
		temp_float = AnalogXx->SprtSum_16;				
		temp_float = ( temp_float / (ADSampleNUM/2) );			//SprtSum是uint64_t类型，先将SprtSum赋值给float型，再对float除以采样点，采样中断执行时间是70us，去掉施加值，执行时间是75us
		rms = (sqrtf(temp_float))*SAMPLE_RMS_MULTIPLE;		//*4是为了转换到32767满度值，使用宏定义，方便采样芯片位数更换
		
		AnalogXx->RMS_16 = rms * CoeffXx/10000.0f;   				//16个采样点的均方根
	}	
}




/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float AnalogCalcACCom(AnalogSampleStructType AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint16 CoeffXx)
*    功    能: 该模拟量通道的所需要的基波或2次谐波或5次谐波有效值
*    入口说明: 
			   *AnalogXx：模拟量通道首地址的指针
				 calcfun：是否计算基波有效值：0-不计算，1-计算
				calchar2：是否计算2次谐波有效值：0-不计算，1-计算
				calchar5：是否计算5次谐波有效值：0-不计算，1-计算
				 CoeffXx：该模拟量通道的系数
*    出口返回: returnval：该模拟量通道的所需要的有效值
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float AnalogCalcXx(AnalogSampleStructType *AnalogXx,Uint8 calcfun,Uint8 calchar2,Uint8 calchar5,Uint16 CoeffXx)
{
	long  real,image;
	long  m;
	float returnval=0.0f;
	float temp;
	
	if(calcfun!=0)   //需要计算基波有效值
	{		
		real = AnalogXx->RealSum >> 10;    //>>10，右移10位，是为了防止平方时溢出
		real = real * real;
        image = AnalogXx->ImageSum >> 10;  //>>10，右移10位，是为了防止平方时溢出
		image = image * image;
		m = (real + image)>>1;            //右移1位为 (R2+I2)/2 ，有效值等于[(实部累加和的平方)加上(虚部累加和的平方)除以2]后再开方
		
		//m = __sqrtf(m);  				   //__sqrtf是浮点运算单元的开方
		//m = m << 14;                     // <<14位，开平方前右移了10位，开平方后应该左移10位，这里左移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	//m = m/10000;                     // /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		//returnval = m * CoeffXx/10000.0f;  //因为系数扩大了10000倍，所以乘以系数后要除以10000
		
		//20170510整型计算改为浮点型计算
		temp = sqrtf(m);  				    	//__sqrtf是浮点运算单元的开方
		//temp = temp *16384.0f;                  	// 浮点乘以16384，相当于定点<<14位，开平方前右移了10位，开平方后应该左移10位，这里左移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	temp = temp *1024.0f*SAMPLE_RMS_MULTIPLE;  	//浮点乘以1024，相当于定点<<10位，开平方前右移了10位，开平方后应该左移10位，再乘以4，相当于扩大了4倍，由AD7607的满度采样值8092变换为32767的满度值
		temp = temp/10000.0f;                   	// /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		returnval = temp * CoeffXx/10000.0f;    	//因为系数扩大了10000倍，所以乘以系数后要除以10000
	}
	else if(calchar5!=0)   //需要计算5次谐波有效值
	{
		real = AnalogXx->RealSum_5 >> 10;   //>>10，右移10位，是为了防止平方时溢出
		real = real * real;
        image = AnalogXx->ImageSum_5 >> 10; //>>10，右移10位，是为了防止平方时溢出
		image = image * image;
		m = (real + image)>>1;             //右移1位为 (R2+I2)/2 ，有效值等于[(实部累加和的平方)加上(虚部累加和的平方)除以2]后再开方

		//m = __sqrtf(m);  				     //__sqrtf是浮点运算单元的开方
		//m = m << 14;                       // <<14位，开平方前左移了10位，开平方后应该右移10位，这里右移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	//m = m/10000;                       // /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		//returnval = m * CoeffXx/10000.0f;     //因为系数扩大了10000倍，所以乘以系数后要除以10000
		
		//20170510整型计算改为浮点型计算
		temp = sqrtf(m);  				    	//__sqrtf是浮点运算单元的开方
		//temp = temp *16384.0f;                  	// 浮点乘以16384，相当于定点<<14位，开平方前右移了10位，开平方后应该左移10位，这里左移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	temp = temp *1024.0f*SAMPLE_RMS_MULTIPLE;  	//浮点乘以1024，相当于定点<<10位，开平方前右移了10位，开平方后应该左移10位，再乘以4，相当于扩大了4倍，由AD7607的满度采样值8092变换为32767的满度值
		temp = temp/10000.0f;                   	// /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		returnval = temp * CoeffXx/10000.0f;  		//因为系数扩大了10000倍，所以乘以系数后要除以10000
		//注：虽然一个基波周波里采集了5个5次谐波，但是采集的32个采样值正好对应5次谐波的一个周波，
		//所以32个采样点乘以5次谐波的正弦余弦表就是一个周波的实部和虚部和，谐波有效值=sprt{(谐波实部和平方+谐波虚部和平方)/2}就是5次谐波的有效值。用继电保护实验也验证了这一点。20160928王东换
	}
	else if(calchar2!=0)   //需要计算2次谐波有效值
	{
		real = AnalogXx->RealSum_2 >> 10;   //>>10，右移10位，是为了防止平方时溢出
		real = real * real;
        image = AnalogXx->ImageSum_2 >> 10; //>>10，右移10位，是为了防止平方时溢出
		image = image * image;
		m = (real + image)>>1;             //右移1位为 (R2+I2)/2 ，有效值等于[(实部累加和的平方)加上(虚部累加和的平方)除以2]后再开方

		//m = __sqrtf(m);  				     //__sqrtf是浮点运算单元的开方
		//m = m << 14;                       // <<14位，开平方前左移了10位，开平方后应该右移10位，这里右移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	//m = m/10000;                       // /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		//returnval = m * CoeffXx/10000.0f;     //因为系数扩大了10000倍，所以乘以系数后要除以10000
		
		//20170510整型计算改为浮点型计算
		temp = sqrtf(m);  				    //__sqrtf是浮点运算单元的开方
		temp = temp *16384.0f;                  // 浮点乘以16384，相当于定点<<14位，开平方前右移了10位，开平方后应该左移10位，这里左移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	 	temp = temp/10000.0f;                   // /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
		returnval = temp * CoeffXx/10000.0f;  //因为系数扩大了10000倍，所以乘以系数后要除以10000
		//注：虽然一个基波周波里采集了5个5次谐波，但是采集的32个采样值正好对应5次谐波的一个周波，
		//所以32个采样点乘以5次谐波的正弦余弦表就是一个周波的实部和虚部和，谐波有效值=sprt{(谐波实部和平方+谐波虚部和平方)/2}就是5次谐波的有效值。用继电保护实验也验证了这一点。20160928王东换
		
	}	
	
	return returnval;
}

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float AnalogLineVoltageCalcCom(AnalogSampleStructType *AnalogUx,AnalogSampleStructType *AnalogUy)
*    功    能: 用Ux、Uy计算Uxy线电压
*    入口说明: *AnalogUx:Ux相电压采样结构指针
			  *AnalogUy:Uy相电压采样结构指针
				CoeffXx:系数
*    出口返回: returnval:用Ux、Uy基波实部和虚部和计算出的Uxy值
*    另    注: Uxy基波实部和=Ux、Uy基波实部和之差
			   Uxy基波需部和=Ux、Uy基波虚部和之差
			   基波有效值=sprt{(基波实部和平方+基波虚部和平方)/2}
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float AnalogCalcULCom(AnalogSampleStructType *AnalogUx,AnalogSampleStructType *AnalogUy,Uint16 CoeffXx)
{
	long  real,image;
	long  m;
	float returnval=0.0;
	float temp;
	
	real  = (AnalogUx->RealSum - AnalogUy->RealSum);   //实部和
	image = (AnalogUx->ImageSum - AnalogUy->ImageSum); //虚部和
	
	real = real >> 10;    //>>10，右移10位，是为了防止平方时溢出
	real = real * real;
	image = image >> 10;  //>>10，右移10位，是为了防止平方时溢出
	image = image * image;
	m = (real + image)>>1;            //右移1位为 (R2+I2)/2 ，有效值等于[(实部累加和的平方)加上(虚部累加和的平方)除以2]后再开方
	
	//m = __sqrtf(m);  				     //__sqrtf是浮点运算单元的开方
	//m = m << 14;                       // <<14位，开平方前左移了10位，开平方后应该右移10位，这里右移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	//m = m/10000;                       // /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
	//returnval = m * CoeffXx/10000.0f;     //因为系数扩大了10000倍，所以乘以系数后要除以10000
	
	//20170510整型计算改为浮点型计算
	temp = sqrtf(m);  				    		//__sqrtf是浮点运算单元的开方
	//temp = temp *16384.0f;                  		// 浮点乘以16384，相当于定点<<14位，开平方前右移了10位，开平方后应该左移10位，这里左移14位，相当于扩大了16倍，由2047满度值变换为32767的满度值
	temp = temp *1024.0f*SAMPLE_RMS_MULTIPLE;  		//浮点乘以1024，相当于定点<<10位，开平方前右移了10位，开平方后应该左移10位，再乘以4，相当于扩大了4倍，由AD7607的满度采样值8092变换为32767的满度值
	temp = temp/10000.0f;                   		// /10000是因为前面乘以sin和cos时，sin值和cos值扩大了10000倍
	returnval = temp * CoeffXx/10000.0f;    		//因为系数扩大了10000倍，所以乘以系数后要除以10000

	return returnval;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void FloatAnalogValLPCheck(void)
*    功    能: 浮点实时模拟量值零漂检验
*    入口说明: 无
*    出口返回: 无
*    另    注: 无
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void FloatAnalogValLPCheck(void)
{		   
	if(FloatRealAnalogVal.Ua<LPVal.UxLP) FloatRealAnalogVal.Ua=0.0f;
	if(FloatRealAnalogVal.Ub<LPVal.UxLP) FloatRealAnalogVal.Ub=0.0f;
	if(FloatRealAnalogVal.Uc<LPVal.UxLP) FloatRealAnalogVal.Uc=0.0f;
	
	if(FloatRealAnalogVal.Iap<LPVal.IxpLP) FloatRealAnalogVal.Iap=0.0f;
	if(FloatRealAnalogVal.Ibp<LPVal.IxpLP) FloatRealAnalogVal.Ibp=0.0f;
	if(FloatRealAnalogVal.Icp<LPVal.IxpLP) FloatRealAnalogVal.Icp=0.0f;
//	if(FloatRealAnalogVal.I0<LPVal.I0LP) FloatRealAnalogVal.I0=0.0f;
    
}

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void Filter_Handle(void)
*    功    能: 20170609，滤波处理，滤除一个点的浪涌干扰
*    入口说明: 无
*    出口返回: 无
*    另    注: 无
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void Filter_Handle(void)
{
//	//A相电流滤除干扰波判别
//	if(FilterValue.Flag_Ia == 0)  											//A相电流滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.Iap >= FilterValue.CompareFixVal_Ix)  			//32点有效值大于比较定值
//		{
//			FilterValue.Flag_Ia=1; 											//A相电流滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_Ia=0; 											//A相电流滤波标志清0		
//	}
//	else if(FilterValue.Flag_Ia == 1)   									//A相电流滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogIap,g_AllParam.Coeff.Iap); 	//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Iap = AnalogIap.RMS_16;
//		
//		if(IntRealAnalogVal_16.Iap >= FilterValue.CompareFixVal_Ix)  		//16个点的有效值也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_Ia= 2; 										//A相电流滤波标志置2，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.Iap = IntRealAnalogVal_16.Iap;  				//将16个点的整型有效值赋值给保护判别值
//			FloatRealAnalogVal.Iap = AnalogIap.RMS_16;      		 		//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			//FloatRealAnalogVal.Iac = AnalogIac.RMS_16;       				//将测量通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_Ia = 0; 										//A相电流滤波标志清0，允许保护判别	
//		}			
//	}
//	else //A相电流滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.Iap < FilterValue.CompareFixVal_Ix)  			//32点有效值小于比较定值
//		{
//			FilterValue.Flag_Ia=0; 											//A相电流滤波标志清0
//		}
//	}
//	
//	//B相电流滤除干扰波判别
//	if(FilterValue.Flag_Ib ==0)  											//B相电流滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.Ibp >= FilterValue.CompareFixVal_Ix)  			//32点有效值大于比较定值
//		{
//			FilterValue.Flag_Ib=1; 											//B相电流滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_Ib=0; 											//B相电流滤波标志清0		
//	}
//	else if(FilterValue.Flag_Ib ==1)  										//B相电流滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogIbp,g_AllParam.Coeff.Ibp); 	//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Ibp = AnalogIbp.RMS_16;
//		if(IntRealAnalogVal_16.Ibp >= FilterValue.CompareFixVal_Ix)  		//16个点的有效值也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_Ib=2; 											//B相电流滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.Ibp = IntRealAnalogVal_16.Ibp;  				//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.Ibp = AnalogIbp.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			//FloatRealAnalogVal.Ibc = AnalogIbc.RMS_16;       				//将测量通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_Ib = 0; 										//B相电流滤波标志清0，允许保护判别	
//		}			
//	}
//	else //B相电流滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.Ibp < FilterValue.CompareFixVal_Ix)  			//32点有效值小于比较定值
//		{
//			FilterValue.Flag_Ib=0; 											//B相电流滤波标志清0
//		}
//	}
//	//C相电流滤除干扰波判别
//	if(FilterValue.Flag_Ic ==0)  //C相电流滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.Icp >= FilterValue.CompareFixVal_Ix)  			//32点有效值大于比较定值
//		{
//			FilterValue.Flag_Ic=1; 											//C相电流滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_Ic=0; 											//C相电流滤波标志清0		
//	}
//	else if(FilterValue.Flag_Ic ==1)										//C相电流滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogIcp,g_AllParam.Coeff.Icp); 	//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Icp = AnalogIcp.RMS_16;
//		
//		if(IntRealAnalogVal_16.Icp >= FilterValue.CompareFixVal_Ix)  		//16个点的有效值也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_Ic=2; 											//C相电流滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.Icp = IntRealAnalogVal_16.Icp;  				//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.Icp = AnalogIcp.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			//FloatRealAnalogVal.Icc = AnalogIcc.RMS_16;       				//将测量通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_Ic = 0; 										//C相电流滤波标志清0，允许保护判别	
//		}			
//	}
//	else //C相电流滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.Icp < FilterValue.CompareFixVal_Ix)  			//32点有效值小于比较定值
//		{
//			FilterValue.Flag_Ic=0; 											//C相电流滤波标志清0
//		}
//	}
//	
//	//零序电流滤除干扰波判别
//	if(FilterValue.Flag_I0 ==0)  											//零序电流滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.I0 >= FilterValue.CompareFixVal_I0)  			//32点有效值大于比较定值
//		{
//			FilterValue.Flag_I0=1; 											//零序电流滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_I0=0; 											//零序电流滤波标志清0		
//	}
//	else if(FilterValue.Flag_I0 ==1)										//零序电流滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogI0,g_AllParam.Coeff.I0); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.I0=AnalogI0.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值

//		if(IntRealAnalogVal_16.I0 >= FilterValue.CompareFixVal_I0)  		//16个点的有效值也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_I0=2;  										//零序电流滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.I0 = IntRealAnalogVal_16.I0;  					//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.I0 = AnalogI0.RMS_16;       					//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_I0 = 0; 										//零序电流滤波标志清0，允许保护判别	
//		}			
//	}
//	else //零序电流滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.I0 < FilterValue.CompareFixVal_I0)  			//32点有效值小于比较定值
//		{
//			FilterValue.Flag_I0=0; 											//零序电流滤波标志清0
//		}
//	}
//	
//	//失压分闸滤除干扰波判别
//	if(FilterValue.Flag_Ux_LOW ==0)        //失压滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.ULMax <= FilterValue.CompareFixVal_Ux_LOW)  	//32点有效值的最大线电压小于比较定值
//		{
//			FilterValue.Flag_Ux_LOW = 1;   									//失压滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否小于比较定值
//		}
//		else 
//			FilterValue.Flag_Ux_LOW = 0;   									//失压滤波标志清0		
//	}
//	else if(FilterValue.Flag_Ux_LOW ==1)   									//失压滤波标志是1,表明已经判断出一次有效值小于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogUa,g_AllParam.Coeff.Ua); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Uab=AnalogUa.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值
//		
//		AnalogCalcACCom_HalfSampleNum(&AnalogUc,g_AllParam.Coeff.Uc); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Ubc=AnalogUc.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值
//		
//		MaxMinULCalcTwo(&IntRealAnalogVal_16);   							//两元件最大最小线电压计算
//		if(IntRealAnalogVal_16.ULMax <= FilterValue.CompareFixVal_Ux_LOW)  	//16个点有效值的最大线电压也小于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_Ux_LOW = 2;    								//失压滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值大于比较定值，表明上一个点的有效值小于比较定值是干扰波形
//		{
//			IntRealAnalogVal.ULMax = IntRealAnalogVal_16.ULMax;  			//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.Uab = AnalogUa.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FloatRealAnalogVal.Ubc = AnalogUc.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_Ux_LOW = 0;    								//失压滤波标志清0，允许保护判别	
//		}			
//	}
//	else //失压滤波标志是2,表明已经连续两次判断出有效值小于比较定值
//	{
//		if(IntRealAnalogVal.ULMax > FilterValue.CompareFixVal_Ux_LOW)  		//32点有效值大于比较定值
//		{
//			FilterValue.Flag_Ux_LOW = 0;    								//失压滤波标志清0
//		}
//	}
//	
//	//有压合闸滤除干扰波判别
//	if(FilterValue.Flag_Ux_HIGH ==0)        								//有压滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.ULMax >= FilterValue.CompareFixVal_Ux_HIGH)  	//32点有效值的最大线电压大于比较定值
//		{
//			FilterValue.Flag_Ux_HIGH = 1;   								//有压滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_Ux_HIGH = 0;   								//有压滤波标志清0		
//	}
//	else if(FilterValue.Flag_Ux_HIGH ==1)   								//有压滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogUa,g_AllParam.Coeff.Ua); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Uab=AnalogUa.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值
//		
//		AnalogCalcACCom_HalfSampleNum(&AnalogUc,g_AllParam.Coeff.Uc); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.Ubc=AnalogUc.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值
//		
//		MaxMinULCalcTwo(&IntRealAnalogVal_16);   							//两元件最大最小线电压计算
//		if(IntRealAnalogVal_16.ULMax >= FilterValue.CompareFixVal_Ux_HIGH)  //16个点有效值的最大线电压也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_Ux_HIGH = 2;    								//有压滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.ULMax = IntRealAnalogVal_16.ULMax;  			//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.Uab = AnalogUa.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FloatRealAnalogVal.Ubc = AnalogUc.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_Ux_HIGH = 0;    								//有压滤波标志清0，允许保护判别	
//		}			
//	}
//	else //有压滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.ULMax < FilterValue.CompareFixVal_Ux_HIGH)  	//32点有效值小于比较定值
//		{
//			FilterValue.Flag_Ux_HIGH = 0;    								//有压滤波标志清0
//		}
//	}
//	
//	//零序过压滤除干扰波判别
//	if(FilterValue.Flag_U0 ==0)        										//零序过压滤波标志是0,表明还没有检测到干扰波
//	{
//		if(IntRealAnalogVal.WU0 >= FilterValue.CompareFixVal_U0)  			//32点有效值的零序过压大于比较定值
//		{
//			FilterValue.Flag_U0 = 1;   										//零序过压滤波标志置1，暂时不允许保护判别，查看下一个点的有效值是否大于比较定值
//		}
//		else 
//			FilterValue.Flag_U0 = 0;   										//零序过压滤波标志清0		
//	}
//	else if(FilterValue.Flag_U0 ==1)   										//零序过压滤波标志是1,表明已经判断出一次有效值大于比较定值
//	{
//		AnalogCalcACCom_HalfSampleNum(&AnalogU0,g_AllParam.Coeff.U0); 		//计算当前点开始的前面16点的均方根值
//		IntRealAnalogVal_16.WU0=AnalogU0.RMS_16;  							//20170612，16点计算，由浮点实时模拟值得到定点实时模拟值
//				
//		if(IntRealAnalogVal_16.WU0 >= FilterValue.CompareFixVal_U0)  		//16个点有效值的零序过压也大于比较定值，表明确实是故障波形
//		{
//			FilterValue.Flag_U0 = 2;    									//零序过压滤波标志清0，允许保护判别
//		}
//		else //16个点的有效值小于比较定值，表明上一个点的有效值大于比较定值是干扰波形
//		{
//			IntRealAnalogVal.WU0 = IntRealAnalogVal_16.WU0; 				//将16个点的有效值赋值给保护判别值
//			FloatRealAnalogVal.WU0 = AnalogU0.RMS_16;       				//将保护通道的16个点的浮点有效值赋值给32点的浮点有效值
//			FilterValue.Flag_U0 = 0;    									//零序过压滤波标志清0，允许保护判别	
//		}			
//	}
//	else //零序过压滤波标志是2,表明已经连续两次判断出有效值大于比较定值
//	{
//		if(IntRealAnalogVal.WU0 < FilterValue.CompareFixVal_U0)  			//32点有效值小于比较定值
//		{
//			FilterValue.Flag_U0 = 0;    									//零序过压滤波标志清0
//		}
//	}
}

Uint16 CompareMaxValue(Uint16 value1, Uint16 value2, Uint16 value3)
{
    Uint16 maxvalue = 0;
    
    if(value1 > value2)
    {
        maxvalue = value1;
    }
    else
    {
        maxvalue = value2;
    }
    
    if(maxvalue < value3)
    {
        maxvalue = value3;
    }
    
    return maxvalue;   
}

Uint16 CompareMinValue(Uint16 value1, Uint16 value2, Uint16 value3)
{
    Uint16 minvalue = 0;
    
    if(value1 > value2)
    {
        minvalue = value2;
    }
    else
    {
        minvalue = value1;
    }  
    
    if(minvalue > value3)
    {
        minvalue = value3;
    }
    
    return minvalue;
}

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void GetIntAnalogValFromFloatAnalogVal(void)
*    功    能: 由浮点实时模拟值得到定点实时模拟值
*    入口说明: 无
*    出口返回: 无
*    另    注: 无
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void GetIntAnalogValFromFloatAnalogVal(void)
{       
    IntRealAnalogVal.Ua = FloatRealAnalogVal.Ua;    
	IntRealAnalogVal.Ub = FloatRealAnalogVal.Ub;
	IntRealAnalogVal.Uc = FloatRealAnalogVal.Uc;
    
    IntRealAnalogVal.ULMax = CompareMaxValue(IntRealAnalogVal.Ua, IntRealAnalogVal.Ub, IntRealAnalogVal.Uc);
    IntRealAnalogVal.ULMin = CompareMinValue(IntRealAnalogVal.Ua, IntRealAnalogVal.Ub, IntRealAnalogVal.Uc);
    
	
	IntRealAnalogVal.Iap  = FloatRealAnalogVal.Iap; //20170512 电流由测量通道转换为保护通道的门槛值，保护满度值6A时，门槛值为5.5A，保护满度值12A时，门槛值为1.1A，门槛值对应码值=32767/10/6*5.5=3004
	IntRealAnalogVal.Ibp  = FloatRealAnalogVal.Ibp;
	IntRealAnalogVal.Icp  = FloatRealAnalogVal.Icp;
    
    IntRealAnalogVal.IpMax = CompareMaxValue(IntRealAnalogVal.Iap, IntRealAnalogVal.Ibp, IntRealAnalogVal.Icp);
    IntRealAnalogVal.IpMin = CompareMinValue(IntRealAnalogVal.Iap, IntRealAnalogVal.Ibp, IntRealAnalogVal.Icp);
    
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void StoreAnalogVal(void)
*    功    能: 存储数据，用于计算功率
*    入口说明: 无
*    出口返回: 无
*    另    注: 存储一个周波数据，置标志，在主循环计算全遥测
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void StoreAnalogVal(void)
{
//	if( (FilterValue.Flag_Ia == 1) || (FilterValue.Flag_Ib == 1) || (FilterValue.Flag_Ic == 1)  //电流滤波标志是1,表明可能检测到的是干扰波，暂时不进行有效值存储，下一个点判断出是否是干扰波再决定是否存储
//		|| (FilterValue.Flag_Ux_LOW == 1) || (FilterValue.Flag_Ux_HIGH == 1) 
//	       || (FilterValue.Flag_I0 ==1) || (FilterValue.Flag_U0 ==1) )
//		return; //直接返回
	
	CalcYCData.SampCount++;
	if(CalcYCData.SampCount >= ADSampleNUM)  //一周波存储一次有效值
	{
		CalcYCData.SampCount = 0;
		
        CalcYCData.Ua[CalcYCData.CalcCount] = FloatRealAnalogVal.Ua;    //
		CalcYCData.Ub[CalcYCData.CalcCount] = FloatRealAnalogVal.Ub;    //
		CalcYCData.Uc[CalcYCData.CalcCount] = FloatRealAnalogVal.Uc;    //
        
		CalcYCData.Iap[CalcYCData.CalcCount] = FloatRealAnalogVal.Iap;    //20170512 电流由测量通道转换为保护通道的门槛值，保护满度值6A时，门槛值为5.5A，保护满度值12A时，门槛值为1.1A，门槛值对应码值=32767/10/6*5.5=3004
		CalcYCData.Ibp[CalcYCData.CalcCount] = FloatRealAnalogVal.Ibp;    //
		CalcYCData.Icp[CalcYCData.CalcCount] = FloatRealAnalogVal.Icp;    //
//		CalcYCData.I0[CalcYCData.CalcCount]  = FloatRealAnalogVal.I0;    //
		
		CalcYCData.CalcFlag = 1;  //够一个周波，可以计算一次相位差
	}
}


void AnalogCalculate(void)
{
//    AnalogCalcACSamp(&AnalogUa,calcfunYes,calchar2No,calchar5No,ADCDMAUa,g_Coeff.Ua); 
//    FloatRealAnalogVal.Ua=AnalogCalcXx(&AnalogUa,calcfunYes,calchar2No,calchar5No,g_Coeff.Ua); 
//    
//    AnalogCalcACSamp(&AnalogUb,calcfunYes,calchar2No,calchar5No,ADCDMAUb,g_Coeff.Ub); 
//    FloatRealAnalogVal.Ub=AnalogCalcXx(&AnalogUb,calcfunYes,calchar2No,calchar5No,g_Coeff.Ub);
//    
//    AnalogCalcACSamp(&AnalogUc,calcfunYes,calchar2No,calchar5No,ADCDMAUc,g_Coeff.Uc); 
//    FloatRealAnalogVal.Uc=AnalogCalcXx(&AnalogUc,calcfunYes,calchar2No,calchar5No,g_Coeff.Uc);

//    AnalogCalcACSamp(&AnalogIap,calcfunYes,calchar2No,calchar5No,ADCDMAIap,g_Coeff.Iap);
//    FloatRealAnalogVal.Iap=AnalogCalcXx(&AnalogIap,calcfunYes,calchar2No,calchar5No,g_Coeff.Iap);

//    AnalogCalcACSamp(&AnalogIbp,calcfunYes,calchar2No,calchar5No,ADCDMAIbp,g_Coeff.Ibp);
//    FloatRealAnalogVal.Ibp=AnalogCalcXx(&AnalogIbp,calcfunYes,calchar2No,calchar5No,g_Coeff.Ibp); //Ib保护通道

//    AnalogCalcACSamp(&AnalogIcp,calcfunYes,calchar2No,calchar5No,ADCDMAIcp,g_Coeff.Icp);
//    FloatRealAnalogVal.Icp=AnalogCalcXx(&AnalogIcp,calcfunYes,calchar2No,calchar5No,g_Coeff.Icp);
    
    
    FloatRealAnalogVal.Ua=AnalogCalcACCom(&AnalogUa,calcfunYes,calchar2No,calchar5No,ADCDMAUa,g_Coeff.Ua);
    FloatRealAnalogVal.Ub=AnalogCalcACCom(&AnalogUb,calcfunYes,calchar2No,calchar5No,ADCDMAUb,g_Coeff.Ub);
    FloatRealAnalogVal.Uc=AnalogCalcACCom(&AnalogUc,calcfunYes,calchar2No,calchar5No,ADCDMAUc,g_Coeff.Uc);
    
    FloatRealAnalogVal.Iap=AnalogCalcACCom(&AnalogIap,calcfunYes,calchar2No,calchar5No,ADCDMAIap,g_Coeff.Iap);
    FloatRealAnalogVal.Ibp=AnalogCalcACCom(&AnalogIbp,calcfunYes,calchar2No,calchar5No,ADCDMAIbp,g_Coeff.Ibp);
    FloatRealAnalogVal.Icp=AnalogCalcACCom(&AnalogIcp,calcfunYes,calchar2No,calchar5No,ADCDMAIcp,g_Coeff.Icp);
	
    
    
	
	FloatAnalogValLPCheck();                 	//零漂检查，20170302经过讨论后，确定用于保护判别的实时模拟量值不进行零漂检查，计算全遥测平均值后再进行零漂检查，用于过滤送显示的全遥测值。
												//但是20170427日，认为应该保护判别值和送显示值都过滤零漂，如果保护判别不过滤，会出现显示值是0，但是当设置的定值很小时，例如0.06A，保护就会误动。
	GetIntAnalogValFromFloatAnalogVal();  	 	//由浮点实时模拟值得到定点实时模拟值
		

	StoreAnalogVal();													//存储模拟量值，计算全遥测使用
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float GetRealPhaseOfX(int32 real,int32 imag) 
*    功    能: 计算单个模拟量X的初始相角
*    入口说明: 
			   real：模拟量通道一个周波的实部和
			   imag：模拟量通道一个周波的虚部和
*    出口返回: returnval：该模拟量通道的初始相角
*    另    注: 余弦表达式时，初相角Φ=arctan[（-I）/R]。正弦表达式时，初相角Φ=arctan[R/I]。本程序中用余弦表达式
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float GetRealPhaseOfX(int32 real,int32 imag) 
{
	float RealPhase_x;

	/*
	//imag = -imag;     //余弦表达式时，初相角Φ=arctan[（-I）/R]。正弦表达式时，初相角Φ=arctan[R/I]。本程序中用余弦表达式
						
	if(fabsf(real)<0.0000001f*fabsf(imag))  //warning:  #1035-D: single-precision operand implicitly converted to double-precision
	{										//变量后面加个f就行了。比如：float a = 1.01f; 或者关闭FPU功能
         RealPhase_x=PI/2.0f;        
    }
	else
	{
    	RealPhase_x=imag/(real*1.0f);	
    	RealPhase_x=fabsf(RealPhase_x);
    	RealPhase_x=atanf(RealPhase_x); //用反正切求出0-90°之间的角度
	}
 
	if((real < 0.0) && (imag >= 0.0))
		RealPhase_x = PI - RealPhase_x;      //第二象限.
	else if((real < 0.0) && (imag < 0.0)) 
  		RealPhase_x = PI + RealPhase_x;      //第三象限.
	else if((real > 0.0) && (imag < 0.0))
		RealPhase_x = 2*PI - RealPhase_x;    //第四象限.
		
    RealPhase_x=RealPhase_x*180.0f/PI;	     //弧度转角度值，转换出的角度值肯定在0-360°之间，所以不用判断是否<0或>360°		 
	
	if(RealPhase_x > 360.0000000f)	RealPhase_x -= 360.0f;
	else if(RealPhase_x < 0.00000000f)RealPhase_x += 360.0f;
	*/
	
	RealPhase_x = atan2(imag,real);         //用反正切2,求出-180°到180°之间的弧度值 
	RealPhase_x = RealPhase_x*180.0f/PI;	//弧度值转角度值，转换出的角度值肯定在-180°到180°之间
	RealPhase_x += 180.0f;                  //角度值加180°，转换为0-360°之间的角度值 
	
	return  RealPhase_x;
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float GetRealPhaseOfUI(int32 realU,int32 imagU,int32 realI,int32 imagI,Uint8 PhaseChNum) 
*    功    能: 计算单个模拟量X的初始相角
*    入口说明: 
			   realU：模拟量通道U一个周波的实部和
			   imagU：模拟量通道U一个周波的虚部和
			   realI：模拟量通道I一个周波的实部和
			   imagI：模拟量通道I一个周波的虚部和
		  PhaseChNum：U、I的通道数差
*    出口返回: returnval：U、I的相位差
*    另    注: 余弦表达式时，初相角Φ=arctan[（-I）/R]。正弦表达式时，初相角Φ=arctan[R/I]。本程序中用余弦表达式
              相位差Φ12=Φ1-Φ2
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float GetRealPhaseOfUI(int32 realU,int32 imagU,int32 realI,int32 imagI,Uint8 PhaseChNum) 
{
	float RealPhase_u,RealPhase_i,RealPhase_ui;
	
    RealPhase_u = GetRealPhaseOfX(realU,imagU);	 //转换出的角度值在0-360°之间，所以不用判断是否<0或>360°		 
    RealPhase_i = GetRealPhaseOfX(realI,imagI);	 //转换出的角度值在0-360°之间，所以不用判断是否<0或>360°		 
	
	//计算电压电流初始相角差RealPhase_ui=RealPhase_u-RealPhase_i+通道之间的角差
	RealPhase_ui = (RealPhase_u - RealPhase_i + PhaseChNum*PhaseChUnit);
	if(RealPhase_ui > 360.0000000f)	RealPhase_ui -= 360.0f;
	else if(RealPhase_ui < 0.00000000f)RealPhase_ui += 360.0f;
	
	return  (RealPhase_ui);
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float PhaseCheck(float temp_float,float temp) 
*    功    能: 相位差检验
*    入口说明: temp_float：当前点相位减去上一点相位的差值
				temp：当前点的相位
*    出口返回: 检验后的相位差
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float PhaseCheck(float temp_float,float temp) 
{
	if((temp_float>0.000000f)&&(temp_float>350.000000000f))//0度左右，本次相角(358)大于上次相角(1)，且差值大于350度，将本次相角转换为0左右的负值，便于平均计算
	{
		 temp-=360.0f;
	}
	else if((temp_float<0.000000f)&&((fabs(temp_float))>350.000000000f))//0度左右，本次相角(2)小于上次相角(358)，且差值绝对值大于350度，将本次相角转换为0左右的正值，便于平均计算
	{
		 temp+=360.0f;
	}
	return temp;
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void CalcUIPhase(void)
*    功    能: 通过基波的实部和，虚部和计算两元件电压电流的相位差
*    入口说明: 无
*    出口返回: 无
*    另    注: 20170619封装为独立函数,计算两元件电压电流的相位差，现在电压电流的相位差是通过基波的实部和，虚部和计算的，也可以通过单相的有功功率和无功功率进行计算
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void CalcUIPhase(void)          
{   
	float temp,temp_float;
    
    temp=GetRealPhaseOfUI(AnalogUa.RealSum,AnalogUa.ImageSum,AnalogIap.RealSum,AnalogIap.ImageSum,0); 			
    if(CalcYCData.CalcCount>0) temp_float=temp-CalcYCData.phase_UaIa[CalcYCData.CalcCount-1]; 			//CalcYCData.CalcCount>0时，和第前一个点做差比较
    else temp_float=temp-CalcYCData.phase_UaIa[CalcYCData.TotalAverageCount-1];                  		//CalcYCData.CalcCount=0时，和第9个点做差比较
    CalcYCData.phase_UaIa[CalcYCData.CalcCount]=PhaseCheck(temp_float,temp);   							//对计算出的相位做检验后赋值到数组中
    
    temp=GetRealPhaseOfUI(AnalogUb.RealSum,AnalogUb.ImageSum,AnalogIbp.RealSum,AnalogIbp.ImageSum,0); 			
    if(CalcYCData.CalcCount>0) temp_float=temp-CalcYCData.phase_UbIb[CalcYCData.CalcCount-1]; 			//CalcYCData.CalcCount>0时，和第前一个点做差比较
    else temp_float=temp-CalcYCData.phase_UbIb[CalcYCData.TotalAverageCount-1];                  		//CalcYCData.CalcCount=0时，和第9个点做差比较
    CalcYCData.phase_UbIb[CalcYCData.CalcCount]=PhaseCheck(temp_float,temp);   							//对计算出的相位做检验后赋值到数组中
    
    temp=GetRealPhaseOfUI(AnalogUc.RealSum,AnalogUc.ImageSum,AnalogIcp.RealSum,AnalogIcp.ImageSum,0); //两元件采样，Uab用Ua，Ucb用Uc		
    if(CalcYCData.CalcCount>0) temp_float=temp-CalcYCData.phase_UcIc[CalcYCData.CalcCount-1]; 			//CalcYCData.CalcCount>0时，和第前一个点做差比较
    else temp_float=temp-CalcYCData.phase_UcIc[CalcYCData.TotalAverageCount-1];                  		//CalcYCData.CalcCount=0时，和第9个点做差比较
    CalcYCData.phase_UcIc[CalcYCData.CalcCount]=PhaseCheck(temp_float,temp);   							//对计算出的相位做检验后赋值到数组中
    
		
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型:void CalcPQTwo_FFT(AnalogSampleStructType *AnalogUab,AnalogSampleStructType *AnalogUcb,AnalogSampleStructType *AnalogIa,AnalogSampleStructType *AnalogIc) 
*    功    能: 使用FFT计算两元件功率，电流使用测量通道的采样值
*    入口说明: 无
*    出口返回: 无
*    另    注: 20170619增加，使用407的DSP库中的快速FFT算法，计算1-15次谐波的有功功率和无功功率。
			   20170619增加，使用407的DSP库中的快速FFT算法，计算出的有功和无功都较准确，点数越多越准确
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void CalcPQTwo_FFT(AnalogSampleStructType *AnalogUa, AnalogSampleStructType *AnalogUb, AnalogSampleStructType *AnalogUc,AnalogSampleStructType *AnalogIa,AnalogSampleStructType *AnalogIb,AnalogSampleStructType *AnalogIc)          
{   
	Uint16 i,k;//,m;//j,
	float tempa=0.0f,tempb=0.0f,tempc=0.0f,temp_pa=0.0f,temp_pb=0.0f,temp_pc=0.0f,temp_qa=0.0f,temp_qb=0.0f,temp_qc=0.0f;//temp_ps=0.0f,temp_qs=0.0f;  temp_floatss=0.0f;	
	//float temp_uab=0.0f,temp_ucb=0.0f,temp_ia=0.0f,temp_ib=0.0f,temp_ic=0.0f;
	AnalogSampleFloatBufStructType SampleBuf_Ua,SampleBuf_Ub,SampleBuf_Uc,SampleBuf_Ia,SampleBuf_Ib,SampleBuf_Ic;	//SampleBuf_Ib,
//	AnalogSampleFloatBufStructType SampleBuf_Temp;   //倒方向使用的临时缓冲区
	float FFTOutBuf_Ua[ADSampleNUM],FFTOutBuf_Ub[ADSampleNUM],FFTOutBuf_Uc[ADSampleNUM],FFTOutBuf_Ia[ADSampleNUM],FFTOutBuf_Ib[ADSampleNUM],FFTOutBuf_Ic[ADSampleNUM];	
	
	arm_rfft_fast_instance_f32 S; 	
	Uint8 ifftFlag=0;
	int8  FFT_Init_Flag;  //FFT格式初始化返回值
		
	//if((AnalogUab->SamplingCounter)==0) k = ((FaultFrontDisturNUM)-1);  //因为采样处理中，是最后将采样点加1的，所以实际采样点是当前采样点-1 20170922
	if((AnalogUa->SamplingCounter)==0) k = ((DZQDisturNUM)-1);  	//因为采样处理中，是最后将采样点加1的，所以实际采样点是当前采样点-1 20170922
	else k = AnalogUa->SamplingCounter-1;						 	//取当前采样点
	
	if(k >= (ADSampleNUM-1)) k = k-(ADSampleNUM-1);  			 	//取当前采样点对应的一个周波中的第一个点
	//else k = (k+(FaultFrontDisturNUM)-(ADSampleNUM-1));			//取当前采样点对应的一个周波中的第一个点 20170922
	else k = (k+(DZQDisturNUM)-(ADSampleNUM-1));				 		//取当前采样点对应的一个周波中的第一个点 20170922
	
	if(k>ADSampleNUM)
	{
      k=k%ADSampleNUM;//K出现过FFC0  20191031

	}	
	//j= k % ADSampleNUM;                 							//0-采样点之间的点，取当前采样点对应的一个周波中的第一个点的直流分量的序号
	
	//20170617增加，导出当前采样点前的最新一周波的采样点
	for (i = 0; i < ADSampleNUM; i++)
	{
		SampleBuf_Ua.Sampledata[i] = AnalogUa->data[k];			//20170618，直接将0-4095之间的采样点送到FFT中去计算
		//SampleBuf_Uab.DCdata[i]     = AnalogUab->DCdata[j];		//20170618，FFT需要的采样点数据不用减去直流分量
		
        SampleBuf_Ub.Sampledata[i] = AnalogUb->data[k];
        
		SampleBuf_Uc.Sampledata[i] = AnalogUc->data[k];	
		//SampleBuf_Ucb.DCdata[i]     = AnalogUcb->DCdata[j];
		
		SampleBuf_Ia.Sampledata[i] = AnalogIa->data[k];	
		//SampleBuf_Ia.DCdata[i]     = AnalogIa->DCdata[j]; 
		
		SampleBuf_Ib.Sampledata[i] = AnalogIb->data[k];	
		//SampleBuf_Ib.DCdata[i]     = AnalogIb->DCdata[j]; 
		
		SampleBuf_Ic.Sampledata[i] = AnalogIc->data[k];	
		//SampleBuf_Ic.DCdata[i]     = AnalogIc->DCdata[j]; 
		
		//k = ( (k+1) % (FaultFrontDisturNUM));   					//采样点序号加1	20170922
		k = ( (k+1) % (DZQDisturNUM));   							//采样点序号加1	20170922
		//j = ( (j+1) % ADSampleNUM);    							//直流分量的序号加1		
	}
	
//	if( ((Uint8)g_AllParam.WiringConfig.IaDFX)  == 1)   //Ia电流倒方向：0-不倒方向，1-倒方向
//	{
//		for (i = 0; i < ADSampleNUM; i++)
//		{
//			SampleBuf_Temp.Sampledata[i] = SampleBuf_Ia.Sampledata[i];	 //将电流一周波采样点缓存到临时缓冲区中
//		}
//		for (i = 0; i < ADSampleNUM; i++)
//		{
//			m = (i + (ADSampleNUM/2) ) % ADSampleNUM;
//			SampleBuf_Ia.Sampledata[i] = SampleBuf_Temp.Sampledata[m];	 //将电流一周波采样点偏移180°
//		}
//	}
//	
//	if( ((Uint8)g_AllParam.WiringConfig.IcDFX) == 1)   //Ic电流倒方向：0-不倒方向，1-倒方向
//	{
//		for (i = 0; i < ADSampleNUM; i++)
//		{
//			SampleBuf_Temp.Sampledata[i] = SampleBuf_Ic.Sampledata[i];	 //将电流一周波采样点缓存到临时缓冲区中
//		}
//		for (i = 0; i < ADSampleNUM; i++)
//		{
//			m = (i + (ADSampleNUM/2) ) % ADSampleNUM;
//			SampleBuf_Ic.Sampledata[i] = SampleBuf_Temp.Sampledata[m];	 //将电流一周波采样点偏移180°
//		}
//	}
	
	FFT_Init_Flag = arm_rfft_fast_init_f32(&S,ADSampleNUM); 		//根据采样点数，对FFT进行格式初始化
	if(FFT_Init_Flag ==0) //FFT格式初始化返回值正确，进行FFT计算，格式初始化错误，返回-1
	{
		//快速FFT输入值SampleBuf_Uab.Sampledata[ADSampleNUM]是当前一周波的ADSampleNUM个0-4095之间的采样点
		//快速FFT输出值FFTOutBuf_Uab[ADSampleNUM]按顺序依次是：直流分量至(ADSampleNUM/2-1)次波的实部和，虚部和
		
		//20160619测试,100MHz系统主频，32点FFT计算一个通道的时间是38us，64点是76us，128点是460us。
		arm_rfft_fast_f32(&S, &SampleBuf_Ua.Sampledata[0], &FFTOutBuf_Ua[0], ifftFlag);        
        arm_rfft_fast_f32(&S, &SampleBuf_Ub.Sampledata[0], &FFTOutBuf_Ub[0], ifftFlag);		
		arm_rfft_fast_f32(&S, &SampleBuf_Uc.Sampledata[0], &FFTOutBuf_Uc[0], ifftFlag);

		arm_rfft_fast_f32(&S, &SampleBuf_Ia.Sampledata[0], &FFTOutBuf_Ia[0], ifftFlag);
		arm_rfft_fast_f32(&S, &SampleBuf_Ib.Sampledata[0], &FFTOutBuf_Ib[0], ifftFlag);
		arm_rfft_fast_f32(&S, &SampleBuf_Ic.Sampledata[0], &FFTOutBuf_Ic[0], ifftFlag);
		
		for (i = 1; i <= HARMONICWAVE_NUM; i++)  //计算1至HARMONICWAVE_NUM次波的实部和，虚部和，HARMONICWAVE_NUM最大值为(ADSampleNUM/2-1)
		{
			/****************************电压幅值的计算**********************************/
			//Uab
			//temp_uab += ((FFTOutBuf_Uab[i*2]*FFTOutBuf_Uab[i*2] + FFTOutBuf_Uab[i*2+1]*FFTOutBuf_Uab[i*2+1]));
			//Ucb
			//temp_ucb += ((FFTOutBuf_Ucb[i*2]*FFTOutBuf_Ucb[i*2] + FFTOutBuf_Ucb[i*2+1]*FFTOutBuf_Ucb[i*2+1]));
			
			/****************************电流幅值的计算**********************************/
			//通道IA--Ia
			//temp_ia += ((FFTOutBuf_Ia[i*2]*FFTOutBuf_Ia[i*2] + FFTOutBuf_Ia[i*2+1]*FFTOutBuf_Ia[i*2+1]));
			//通道IB--Ib
			//temp_ib += ((FFTOutBuf_Ib[i*2]*FFTOutBuf_Ib[i*2] + FFTOutBuf_Ib[i*2+1]*FFTOutBuf_Ib[i*2+1]));
			//通道IC--Ic
			//temp_ic += ((FFTOutBuf_Ic[i*2]*FFTOutBuf_Ic[i*2] + FFTOutBuf_Ic[i*2+1]*FFTOutBuf_Ic[i*2+1]));
			
			//Pa,Qa的计算
			temp_pa += FFTOutBuf_Ua[i*2] * FFTOutBuf_Ia[i*2] + FFTOutBuf_Ua[i*2+1] * FFTOutBuf_Ia[i*2+1];    //有功功率：p=Ur*Ir + Ui*Ii
			temp_qa += FFTOutBuf_Ua[i*2+1] * FFTOutBuf_Ia[i*2] - FFTOutBuf_Ua[i*2] * FFTOutBuf_Ia[i*2+1];    //无功功率：q=Ui*Ir - Ur*Ii	
			//temp_qa += FFTOutBuf_Uab[i*2] * FFTOutBuf_Ia[i*2+1] - FFTOutBuf_Uab[i*2+1] * FFTOutBuf_Ia[i*2];  //无功功率：q=Ur*Ii - Ui*Ir，这样计算出的和实际标准源显示的无功功率的符号相反	
			
            //Pb,Qb的计算
			temp_pb += FFTOutBuf_Ub[i*2] * FFTOutBuf_Ib[i*2] + FFTOutBuf_Ub[i*2+1] * FFTOutBuf_Ib[i*2+1];    //有功功率：p=Ur*Ir + Ui*Ii
			temp_qb += FFTOutBuf_Ub[i*2+1] * FFTOutBuf_Ib[i*2] - FFTOutBuf_Ub[i*2] * FFTOutBuf_Ib[i*2+1];    //无功功率：q=Ui*Ir - Ur*Ii
            
			//Pc,Qc的计算
			temp_pc += FFTOutBuf_Uc[i*2] * FFTOutBuf_Ic[i*2] + FFTOutBuf_Uc[i*2+1] * FFTOutBuf_Ic[i*2+1];    //有功功率：p=Ur*Ir + Ui*Ii
			temp_qc += FFTOutBuf_Uc[i*2+1] * FFTOutBuf_Ic[i*2] - FFTOutBuf_Uc[i*2] * FFTOutBuf_Ic[i*2+1];    //无功功率：q=Ui*Ir - Ur*Ii	
		}
		
		/*
		//电压电流总有效值的计算
		temp_uab = __sqrtf(temp_uab/2);
		temp_ucb = __sqrtf(temp_ucb/2);
		temp_iac = __sqrtf(temp_iac/2);
		temp_ibc = __sqrtf(temp_ibc/2);
		temp_icc = __sqrtf(temp_icc/2);
		*/
		
	/*#ifdef AD_CHIP_TYPE		//如果定义了AD芯片类型，就按AD7606处理，否则按照AD7607处理
		//有功，无功计算
		temp_pa /= 819.2f;	//2018331，实际测试，128点采样，AD7606时，需要除以819.2。需要进一步分析除以819.2的原因
		temp_qa /= 819.2f;
		temp_pc /= 819.2f;	
		temp_qc /= 819.2f;		
	#else	
		temp_pa /= 51.2f;	//20170814，实际测试，128点采样，AD7607时，需要除以51.2。需要进一步分析除以51.2的原因
		temp_qa /= 51.2f;
		temp_pc /= 51.2f;	
		temp_qc /= 51.2f;
	#endif*/
	
		
		temp_pa /= 8.0f;	//20170619，实际测试，64点采样时，需要除以8。需要进一步分析除以8的原因
		temp_qa /= 8.0f;
        
        temp_pb /= 8.0f;	
		temp_qb /= 8.0f;
        
		temp_pc /= 8.0f;	
		temp_qc /= 8.0f;
		/*
		temp_pa /= 2.0f;	//20170619，实际测试，32点采样时，需要除以2。需要进一步分析除以2的原因
		temp_qa /= 2.0f;
		temp_pc /= 2.0f;	
		temp_qc /= 2.0f;
		*/
		
	}		
	
	tempa = (g_Coeff.Ua /10000.0f) * (g_Coeff.Iap/10000.0f); //电压通道系数和电流通道系数的乘积
    tempb = (g_Coeff.Ub /10000.0f) * (g_Coeff.Ibp/10000.0f); //电压通道系数和电流通道系数的乘积
	tempc = (g_Coeff.Uc /10000.0f) * (g_Coeff.Icp/10000.0f); //电压通道系数和电流通道系数的乘积

	temp_pa = temp_pa * tempa;   //乘以电压通道系数和电流通道系数		
	temp_qa = temp_qa * tempa;   //乘以电压通道系数和电流通道系数
	
    temp_pb = temp_pb * tempb;
	temp_qb = temp_qb * tempb;
    
	temp_pc = temp_pc * tempc;
	temp_qc = temp_qc * tempc;
	
//	//因为FFT是采样点乘积求功率，单PT时，一个电压没有采样点，所以使用UIcosφ计算没有施加电压的通道的功率。
//	if((((Uint8)g_AllParam.WiringConfig.DYCYXB) == SinglePT_Uab_U1)||(((Uint8)g_AllParam.WiringConfig.DYCYXB) == SinglePT_Uab_U2))  		 	//电压采样相别：1,2：单PT-Uab，Ucb的功率使用UIcosφ计算
//	{
//		//temp1=FloatAllYcAnalogVal.Item.Ubc;
//		temp1=FloatAllYcAnalogVal.Item.Uab;
//        temp2=FloatAllYcAnalogVal.Item.Icp;
//		temp_pc = temp1*temp2*cosf(FloatAllYcAnalogVal.Item.angleUcIc*PI/180.0f); //注意：没有在这里再判断Ic倒方向，是因为angleUcIc在求平均值后已经对是否倒方向判别了
//		temp_qc = temp1*temp2*sinf(FloatAllYcAnalogVal.Item.angleUcIc*PI/180.0f);	//乘以10，因为保护满度值是100A，而功率计算只要求10A以内计算准确就可以
//	}
//	else if((((Uint8)g_AllParam.WiringConfig.DYCYXB) == SinglePT_Ubc_U1)||(((Uint8)g_AllParam.WiringConfig.DYCYXB) == SinglePT_Ubc_U2))   	//电压采样相别：1：单PT-Ucb，Uab的功率使用UIcosφ计算
//	{
//		//temp1=FloatAllYcAnalogVal.Item.Uab;
//		temp1=FloatAllYcAnalogVal.Item.Ubc;
//        temp2=FloatAllYcAnalogVal.Item.Iap;
//		temp_pa = temp1*temp2*cosf(FloatAllYcAnalogVal.Item.angleUaIa*PI/180.0f); //注意：没有在这里再判断Ia倒方向，是因为angleUaIa在求平均值后已经对是否倒方向判别了
//		temp_qa = temp1*temp2*sinf(FloatAllYcAnalogVal.Item.angleUaIa*PI/180.0f);
//	}
	
	//20180224,temp_ps = temp_pa + temp_pc;
	//20180224,temp_qs = temp_qa + temp_qc;
	
	//功率值存储，乘以功率转换系数后的功率值
	tempa = K_ForFixValChange.P_Coefficient;	//20180508，仅此一处使用
	
	//CalcYCData.Pa[CalcYCData.CalcCount] = temp_pa * temp1*10; //使用保护通道采样点计算功率乘积时，需要乘以10，因为保护满度值是100A，而功率计算只要求10A以内计算准确就可以	
	
	CalcYCData.Pa[CalcYCData.CalcCount] = temp_pa * tempa;      //因为使用的测量通道采样点计算功率乘积的，硬件上测量通道采样点放大了10倍,所以这里不用再乘以10	
	CalcYCData.Pb[CalcYCData.CalcCount] = temp_pb * tempa;
    CalcYCData.Pc[CalcYCData.CalcCount] = temp_pc * tempa;
	//20180224,CalcYCData.Ps[CalcYCData.CalcCount] = temp_ps * temp1;
	CalcYCData.Qa[CalcYCData.CalcCount] = temp_qa * tempa;
    CalcYCData.Qb[CalcYCData.CalcCount] = temp_qb * tempa;
	CalcYCData.Qc[CalcYCData.CalcCount] = temp_qc * tempa;
	//20180224,CalcYCData.Qs[CalcYCData.CalcCount] = temp_qs * temp1; 
	
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void GetFloatAllYcVal1FromFloatAllYcVal2(FloatAllYcUnionType *allycval) 
*    功    能: 由浮点二次全遥测的码值乘以系数得到浮点二次全遥测值
*    入口说明: 无
*    出口返回: 无
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void GetFloatAllYcVal2FromFloatAllYcAnalogVal(FloatAllYcUnionType *allycval)  
{			
    FloatAllYcVal2.Item.Ua = allycval->Item.Ua * K_ForFloatAllYc.Ux;
    FloatAllYcVal2.Item.Ub = allycval->Item.Ub * K_ForFloatAllYc.Ux;
	FloatAllYcVal2.Item.Uc = allycval->Item.Uc * K_ForFloatAllYc.Ux;	
    
	FloatAllYcVal2.Item.Iap = allycval->Item.Iap * K_ForFloatAllYc.Ux;
	FloatAllYcVal2.Item.Ibp = allycval->Item.Ibp * K_ForFloatAllYc.Ix;
	FloatAllYcVal2.Item.Icp = allycval->Item.Icp * K_ForFloatAllYc.Ix;
//	FloatAllYcVal2.Item.I0  = allycval->Item.I0  * K_ForFloatAllYc.I0;

	
	FloatAllYcVal2.Item.Ps = allycval->Item.Ps * K_ForFloatAllYc.PQ;	//总有功功率
	FloatAllYcVal2.Item.Qs = allycval->Item.Qs * K_ForFloatAllYc.PQ;	//总无功功率	
	FloatAllYcVal2.Item.Ss = allycval->Item.Ss * K_ForFloatAllYc.PQ;	//总视在功率
	FloatAllYcVal2.Item.Cos = allycval->Item.Cos;

	FloatAllYcVal2.Item.Pa = allycval->Item.Pa * K_ForFloatAllYc.PQ;   	//A相有功功率
	FloatAllYcVal2.Item.Pb = allycval->Item.Pb * K_ForFloatAllYc.PQ;   	//B相有功功率
	FloatAllYcVal2.Item.Pc = allycval->Item.Pc * K_ForFloatAllYc.PQ;	//C相有功功率
	
	FloatAllYcVal2.Item.Qa = allycval->Item.Qa * K_ForFloatAllYc.PQ;	//A相无功功率
	FloatAllYcVal2.Item.Qb = allycval->Item.Qb * K_ForFloatAllYc.PQ;	//B相无功功率
	FloatAllYcVal2.Item.Qc = allycval->Item.Qc * K_ForFloatAllYc.PQ;	//C相无功功率
    
    FloatAllYcVal2.Item.Sa = allycval->Item.Sa * K_ForFloatAllYc.PQ;     //视在功率
    FloatAllYcVal2.Item.Sb = allycval->Item.Sb * K_ForFloatAllYc.PQ;
    FloatAllYcVal2.Item.Sc = allycval->Item.Sc * K_ForFloatAllYc.PQ;
    
    FloatAllYcVal2.Item.Cosa = allycval->Item.Cosa;  //功率因数
    FloatAllYcVal2.Item.Cosb = allycval->Item.Cosb;
    FloatAllYcVal2.Item.Cosc = allycval->Item.Cosc;    
	
	FloatAllYcVal2.Item.Freq = allycval->Item.Freq * K_ForFloatAllYc.Freq;
	
	FloatAllYcVal2.Item.angleUaIa = allycval->Item.angleUaIa;				//浮点型角度
	FloatAllYcVal2.Item.angleUbIb = allycval->Item.angleUbIb;				//浮点型角度
	FloatAllYcVal2.Item.angleUcIc = allycval->Item.angleUcIc;				//浮点型角度
	FloatAllYcVal2.Item.angleU0I0 = allycval->Item.angleU0I0;				//浮点型角度
        
}

/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: float GetAverValue_Bubble_Sort_Delete(float *pData,Uint16 const Length,Uint16 const CutCount)
*    功    能: 冒泡法对数组进行排序，去掉CutCount个小值和CutCount个大值后，求出平均值 
*    入口说明: *pData：数组首地址
				Length：数组长度
				CutCount：想去掉的大值和小值的个数
*    出口返回: 去掉CutCount个小值和CutCount个大值后，求出的平均值
*    另    注: 20170614增加
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
float GetAverValue_Bubble_Sort_Delete(float *pData,Uint16 const Length,Uint16 const CutCount)
{   
	Uint16 i,j,pos;
	float tempdata;   
	float temp_aver; 
	
	if(Length <= CutCount * 2)
		return 0;
	i = Length - 1;
	
	// 排序   
	while ( i > 0) 
	{   
		pos= 0; //每趟开始时,无记录交换  
		for (j = 0; j< i; j++)  
		if (*(pData + j) > *(pData + j + 1))  //当前点比下一个点大，则交换位置，保证最大点在最后 
		{   
			tempdata = *(pData + j);   
			*(pData + j) = *(pData + j + 1);   
			*(pData + j + 1) = tempdata; 
			pos = j;
		}    
		i= pos; //为下一趟排序作准备  
	 }  
//	for (i = 0; i < Length - 1; i++) // N点排序，最大值在最后   
//	{   
//		for (j = 0; j < Length - i - 1; j++)  //每经过一次冒泡，则减少下一次比较次数   
//		if (*(pData + j) > *(pData + j + 1))  //当前点比下一个点大，则交换位置，保证最大点在最后 
//		{   
//			tempdata = *(pData + j);   
//			*(pData + j) = *(pData + j + 1);   
//			*(pData + j + 1) = tempdata; 
//		}   
//	}   
	/*
	//将排序后的数组，按照去掉CutCount个小值和CutCount个大值后，再将要保留数据放在数组第0个开始的位置
	for (i = 0; i < Length - 2 * CutCount; i++)   
	{ 
		*(pData + i) = *(pData + i + CutCount); 
	}
	*/
	
	 //去掉CutCount个小值和CutCount个大值后，求出平均值 
	tempdata=0;
	 
	 for(i = CutCount; i < (Length - CutCount); i++)   
	{ 
		tempdata += *(pData + i);  
	}
	
	temp_aver = tempdata /(Length - 2*CutCount);
	 
	return temp_aver;
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void FloatAllYcVal2LPCheck(void)
*    功    能: 浮点全遥测2次值的零漂检验
*    入口说明: 无
*    出口返回: 无
*    另    注: 无
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void FloatAllYcVal2LPCheck(void)
{		
	float temp_ps,temp_qs,temp_ss;
    float temp_p,temp_q,temp_s;

    
    if(FloatAllYcAnalogVal.Item.Ua < LPVal.UxLP) FloatAllYcAnalogVal.Item.Ua=0.0f;
    if(FloatAllYcAnalogVal.Item.Ub < LPVal.UxLP) FloatAllYcAnalogVal.Item.Ub=0.0f;
	if(FloatAllYcAnalogVal.Item.Uc < LPVal.UxLP) FloatAllYcAnalogVal.Item.Uc=0.0f;
	
	if(FloatAllYcAnalogVal.Item.Iap < LPVal.IxpLP) FloatAllYcAnalogVal.Item.Iap=0.0f;
	if(FloatAllYcAnalogVal.Item.Ibp < LPVal.IxpLP) FloatAllYcAnalogVal.Item.Ibp=0.0f;
	if(FloatAllYcAnalogVal.Item.Icp < LPVal.IxpLP) FloatAllYcAnalogVal.Item.Icp=0.0f;

	
    if((FloatAllYcAnalogVal.Item.Ua<=LPVal.UxLP)||(FloatAllYcAnalogVal.Item.Iap<=LPVal.IxpLP)) //电压或电流小于零漂，功率和相角直接赋值为0，不再计算
	{			
		FloatAllYcAnalogVal.Item.Pa=0;
		FloatAllYcAnalogVal.Item.Qa=0;
		FloatAllYcAnalogVal.Item.angleUaIa=0;
	}
    
	if((FloatAllYcAnalogVal.Item.Ub<=LPVal.UxLP)||(FloatAllYcAnalogVal.Item.Ibp<=LPVal.IxpLP)) //电压或电流小于零漂，功率和相角直接赋值为0，不再计算
	{			
		FloatAllYcAnalogVal.Item.Pb=0;
		FloatAllYcAnalogVal.Item.Qb=0;
		FloatAllYcAnalogVal.Item.angleUbIb=0;
	}
    
    if((FloatAllYcAnalogVal.Item.Uc<=LPVal.UxLP)||(FloatAllYcAnalogVal.Item.Icp<=LPVal.IxpLP)) //电压或电流小于零漂，功率和相角直接赋值为0，不再计算
	{			
		FloatAllYcAnalogVal.Item.Pc=0;
		FloatAllYcAnalogVal.Item.Qc=0;
		FloatAllYcAnalogVal.Item.angleUcIc=0;
	}
    
	
	//20180224，将总功率和视在功率的计算放在零漂过滤之后再计算，防止Pa和Pc各有一点零漂值时，加出来的ps没有过滤掉	
	temp_ps = FloatAllYcAnalogVal.Item.Pa + FloatAllYcAnalogVal.Item.Pb + FloatAllYcAnalogVal.Item.Pc;
	temp_qs = FloatAllYcAnalogVal.Item.Qa + FloatAllYcAnalogVal.Item.Qb + FloatAllYcAnalogVal.Item.Qc;
	
	//20170619，根据cosφ=Ps/Ss计算功率因数
	temp_ss = sqrtf(temp_ps*temp_ps + temp_qs*temp_qs);
	if(temp_ss < 0.001f) FloatAllYcAnalogVal.Item.Cos = 0.0f;
	else if(temp_ps > temp_ss) FloatAllYcAnalogVal.Item.Cos = 1.0f;
	else FloatAllYcAnalogVal.Item.Cos = temp_ps/temp_ss;      
	
	//计算出的功率平均值赋值给全遥测值
	FloatAllYcAnalogVal.Item.Ps = temp_ps;
	FloatAllYcAnalogVal.Item.Qs = temp_qs; 
	FloatAllYcAnalogVal.Item.Ss = temp_ss;
    
    //A相功率因数
    temp_p = FloatAllYcAnalogVal.Item.Pa;
    temp_q = FloatAllYcAnalogVal.Item.Qa;
    
    temp_s = sqrtf(temp_p * temp_p + temp_q * temp_q);
    if(temp_s < 0.001f) 
    {
        FloatAllYcAnalogVal.Item.Cosa = 0.0f;
    }
    else if(temp_p > temp_s)
    {
        FloatAllYcAnalogVal.Item.Cosa = 1.0f;
    }
    else
    {
        FloatAllYcAnalogVal.Item.Cosa = temp_ps / temp_ss;
    }
    
    FloatAllYcAnalogVal.Item.Sa = temp_s;
    
    //B相功率因数
    temp_p = FloatAllYcAnalogVal.Item.Pb;
    temp_q = FloatAllYcAnalogVal.Item.Qb;
    
    temp_s = sqrtf(temp_p * temp_p + temp_q * temp_q);
    if(temp_s < 0.001f) 
    {
        FloatAllYcAnalogVal.Item.Cosb = 0.0f;
    }
    else if(temp_p > temp_s)
    {
        FloatAllYcAnalogVal.Item.Cosb = 1.0f;
    }
    else
    {
        FloatAllYcAnalogVal.Item.Cosb = temp_ps / temp_ss;
    }
    
    FloatAllYcAnalogVal.Item.Sb = temp_s;
    
    //C相功率因数
    temp_p = FloatAllYcAnalogVal.Item.Pc;
    temp_q = FloatAllYcAnalogVal.Item.Qc;
    
    temp_s = sqrtf(temp_p * temp_p + temp_q * temp_q);
    if(temp_s < 0.001f) 
    {
        FloatAllYcAnalogVal.Item.Cosc = 0.0f;
    }
    else if(temp_p > temp_s)
    {
        FloatAllYcAnalogVal.Item.Cosc = 1.0f;
    }
    else
    {
        FloatAllYcAnalogVal.Item.Cosc = temp_ps / temp_ss;
    } 

    FloatAllYcAnalogVal.Item.Sc = temp_s;    
	
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void CalcPQTwo_AverValue(void)
*    功    能: 计算两元件功率平均值
*    入口说明: 
*    出口返回: 
*    另    注: 20170614增加
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void CalcPQTwo_AverValue(void)
{		
	float temp_pa=0.0f,temp_pb=0.0f,temp_pc=0.0f,temp_qa=0.0f,temp_qb=0.0f,temp_qc=0.0f;	//temp_ps=0.0f,temp_qs=0.0f,temp_ss=0.0f,temp=0.0f,temp2=0.0f,
		
	//冒泡法对数组排序，去CutCount个大值CutCount个小值后，再求平均值
	temp_pa = GetAverValue_Bubble_Sort_Delete(CalcYCData.Pa,CalcYCData.TotalAverageCount,CalcYCData.CutCount); 
    temp_pb = GetAverValue_Bubble_Sort_Delete(CalcYCData.Pb,CalcYCData.TotalAverageCount,CalcYCData.CutCount);    
	temp_pc = GetAverValue_Bubble_Sort_Delete(CalcYCData.Pc,CalcYCData.TotalAverageCount,CalcYCData.CutCount);  
	//20180224,temp_ps = GetAverValue_Bubble_Sort_Delete(CalcYCData.Ps,CalcYCData.TotalAverageCount,CalcYCData.CutCount);  
	temp_qa = GetAverValue_Bubble_Sort_Delete(CalcYCData.Qa,CalcYCData.TotalAverageCount,CalcYCData.CutCount); 
    temp_qb = GetAverValue_Bubble_Sort_Delete(CalcYCData.Qb,CalcYCData.TotalAverageCount,CalcYCData.CutCount);    
	temp_qc = GetAverValue_Bubble_Sort_Delete(CalcYCData.Qc,CalcYCData.TotalAverageCount,CalcYCData.CutCount);  
	//20180224,temp_qs = GetAverValue_Bubble_Sort_Delete(CalcYCData.Qs,CalcYCData.TotalAverageCount,CalcYCData.CutCount);  
	/*	
	temp_ps = temp_pa + temp_pc;
	temp_qs = temp_qa + temp_qc;
	//20170619，根据cosφ=Ps/Ss计算功率因数
	temp_ss = sqrtf(temp_ps*temp_ps+temp_qs*temp_qs);
	if(temp_ss < 1.00f) FloatAllYcAnalogVal.Item.Cos = 0.0f;
	else if(temp_ps > temp_ss) FloatAllYcAnalogVal.Item.Cos = 1.0f;
	else FloatAllYcAnalogVal.Item.Cos = temp_ps/temp_ss;				
	
	//计算出的功率平均值赋值给全遥测值
	FloatAllYcAnalogVal.Item.Ps = temp_ps;
	FloatAllYcAnalogVal.Item.Qs = temp_qs; 
	FloatAllYcAnalogVal.Item.Ss = temp_ss;
	*/
	FloatAllYcAnalogVal.Item.Pa = temp_pa;
	FloatAllYcAnalogVal.Item.Pb = temp_pb;
	FloatAllYcAnalogVal.Item.Pc = temp_pc;
	
	FloatAllYcAnalogVal.Item.Qa = temp_qa;
	FloatAllYcAnalogVal.Item.Qb = temp_qb;
	FloatAllYcAnalogVal.Item.Qc = temp_qc;
	
	//20160616，根据有功功率和无功功率计算电压和电流的相位差，没有使用。现在是通过基波的实部和，虚部和计算电压电流相位差的
	// FloatAllYcAnalogVal.Item.angleUaIa = GetPhaseFromPQ(temp_pa,temp_qa);	 //根据有功功率和无功功率计算电压和电流的相位差，转换出的角度值在0-360°之间，所以不用判断是否<0或>360°	
	// FloatAllYcAnalogVal.Item.angleUcIc = GetPhaseFromPQ(temp_pc,temp_qc);	 //根据有功功率和无功功率计算电压和电流的相位差，转换出的角度值在0-360°之间，所以不用判断是否<0或>360°
	
	//20160616，以下计算在每20ms计算一次功率时处理了
	/*
	temp=K_ForFixValChange.P_Coefficient;	//20180508，未用
	//temp2=256.0f; //20170614，通过实际仿真，推导出的采样点乘积计算的功率和相位计算出的功率的码值的关系
	temp2=25.60f; //20170614，通过实际仿真，推导出的采样点乘积计算的功率和相位计算出的功率的码值的关系，因为使用的测量通道采样点计算乘积的，硬件上测量通道采样点放大了10倍
	
	FloatAllYcAnalogVal.Item.Pa=temp_pa*temp*temp2*10;
	FloatAllYcAnalogVal.Item.Pc=temp_pc*temp*temp2*10;
	FloatAllYcAnalogVal.Item.Ps=temp_ps*temp*temp2*10;
	FloatAllYcAnalogVal.Item.Qa=temp_qa*temp*temp2*10;
	FloatAllYcAnalogVal.Item.Qc=temp_qc*temp*temp2*10;
	FloatAllYcAnalogVal.Item.Qs=temp_qs*temp*temp2*10; 	
	*/
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void CalcYCAverValue(void)
*    功    能: 平均遥测值计算
*    入口说明: 
*    出口返回: 
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void CalcYCAverValue(void)
{			
	//冒泡法对数组排序，去CutCount个大值CutCount个小值后，再求平均值

    FloatAllYcAnalogVal.Item.Ua = GetAverValue_Bubble_Sort_Delete(CalcYCData.Ua,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
    FloatAllYcAnalogVal.Item.Ub = GetAverValue_Bubble_Sort_Delete(CalcYCData.Ub,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
	FloatAllYcAnalogVal.Item.Uc = GetAverValue_Bubble_Sort_Delete(CalcYCData.Uc,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
    
	FloatAllYcAnalogVal.Item.Iap = GetAverValue_Bubble_Sort_Delete(CalcYCData.Iap,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
	FloatAllYcAnalogVal.Item.Ibp = GetAverValue_Bubble_Sort_Delete(CalcYCData.Ibp,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
	FloatAllYcAnalogVal.Item.Icp = GetAverValue_Bubble_Sort_Delete(CalcYCData.Icp,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
//	FloatAllYcAnalogVal.Item.I0  = GetAverValue_Bubble_Sort_Delete(CalcYCData.I0, CalcYCData.TotalAverageCount,CalcYCData.CutCount);
	
	
	CalcPQTwo_AverValue();  //计算两元件功率平均值


    FloatAllYcAnalogVal.Item.angleUaIa = GetAverValue_Bubble_Sort_Delete(CalcYCData.phase_UaIa,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
    if(FloatAllYcAnalogVal.Item.angleUaIa > 360.0f) FloatAllYcAnalogVal.Item.angleUaIa -= 360.0f;  //求平均值后要校正范围，否则会出现负值
    else if(FloatAllYcAnalogVal.Item.angleUaIa < 0.00000000f) FloatAllYcAnalogVal.Item.angleUaIa += 360.0f;
    
    FloatAllYcAnalogVal.Item.angleUbIb = GetAverValue_Bubble_Sort_Delete(CalcYCData.phase_UbIb,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
    if(FloatAllYcAnalogVal.Item.angleUbIb > 360.0f) FloatAllYcAnalogVal.Item.angleUbIb -= 360.0f;  //求平均值后要校正范围，否则会出现负值
    else if(FloatAllYcAnalogVal.Item.angleUbIb < 0.00000000f) FloatAllYcAnalogVal.Item.angleUbIb += 360.0f;

    FloatAllYcAnalogVal.Item.angleUcIc = GetAverValue_Bubble_Sort_Delete(CalcYCData.phase_UcIc,CalcYCData.TotalAverageCount,CalcYCData.CutCount);
    if(FloatAllYcAnalogVal.Item.angleUcIc > 360.0f) FloatAllYcAnalogVal.Item.angleUcIc -= 360.0f;  //求平均值后要校正范围，否则会出现负值
    else if(FloatAllYcAnalogVal.Item.angleUcIc < 0.00000000f) FloatAllYcAnalogVal.Item.angleUcIc += 360.0f;

	
	FloatAllYcAnalogVal.Item.Freq = FloatRealAnalogVal.Freq;
	
	FloatAllYcVal2LPCheck();    //浮点全遥测2次值的零漂检验，放在最后，等待所有遥测值计算完毕再进行判别
}


/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void GetIntAllYcValFromFloatAllYcVal2(void)  
*    功    能: 由浮点二次全遥测值得到定点全遥测值
*    入口说明: 无
*    出口返回: 无
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void GetIntAllYcValFromFloatAllYcVal2(void)  
{			    
    IntAllYcVal.Item.Ua = FloatAllYcAnalogVal.Item.Ua;
	IntAllYcVal.Item.Ub = FloatAllYcAnalogVal.Item.Ub;
	IntAllYcVal.Item.Uc = FloatAllYcAnalogVal.Item.Uc;
	
	IntAllYcVal.Item.Iap = FloatAllYcAnalogVal.Item.Iap;
	IntAllYcVal.Item.Ibp = FloatAllYcAnalogVal.Item.Ibp;
	IntAllYcVal.Item.Icp = FloatAllYcAnalogVal.Item.Icp;	
//	IntAllYcVal.Item.I0 = FloatAllYcAnalogVal.Item.I0;
	
	IntAllYcVal.Item.Ps = FloatAllYcAnalogVal.Item.Ps;	//总有功功率
	IntAllYcVal.Item.Qs = FloatAllYcAnalogVal.Item.Qs;	//总无功功率
	IntAllYcVal.Item.Ss = FloatAllYcAnalogVal.Item.Ss;	//总视在功率
	IntAllYcVal.Item.Cos= FloatAllYcAnalogVal.Item.Cos*YC_MAX_CODEVALUE;
	
	IntAllYcVal.Item.Pa = FloatAllYcAnalogVal.Item.Pa;	//A相有功功率
	IntAllYcVal.Item.Pb = FloatAllYcAnalogVal.Item.Pb;	//B相有功功率
	IntAllYcVal.Item.Pc = FloatAllYcAnalogVal.Item.Pc;	//C相有功功率
	
	IntAllYcVal.Item.Qa = FloatAllYcAnalogVal.Item.Qa;	//A相无功功率
	IntAllYcVal.Item.Qb = FloatAllYcAnalogVal.Item.Qb;	//B相无功功率
	IntAllYcVal.Item.Qc = FloatAllYcAnalogVal.Item.Qc;	//C相无功功率	
	
	IntAllYcVal.Item.angleUaIa = FloatAllYcAnalogVal.Item.angleUaIa * ANGLE_COEFFICIENT;//浮点型角度乘以转换系数等于码值
	IntAllYcVal.Item.angleUbIb = FloatAllYcAnalogVal.Item.angleUbIb * ANGLE_COEFFICIENT;//浮点型角度乘以转换系数等于码值
	IntAllYcVal.Item.angleUcIc = FloatAllYcAnalogVal.Item.angleUcIc * ANGLE_COEFFICIENT;//浮点型角度乘以转换系数等于码值
	IntAllYcVal.Item.angleU0I0 = FloatAllYcAnalogVal.Item.angleU0I0 * ANGLE_COEFFICIENT;//浮点型角度乘以转换系数等于码值
	IntAllYcVal.Item.Freq = FloatAllYcAnalogVal.Item.Freq;
		
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void CalcAllYCData(void)
*    功    能: 全遥测计算
*    入口说明: 无
*    出口返回: 无
*    另    注: 在主循环中实时查询标志，计算全遥测
     备    注：20170118测试，开启FPU功能，计算全遥测的处理，不计算PQ时，执行一次全遥测处理是25us，计算PQ时，执行一次全遥测处理是60us。
			   20170118测试，关闭FPU功能，计算全遥测的处理，不计算PQ时，执行一次全遥测处理是125us，计算PQ时，执行一次全遥测处理是320us。
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void CalcAllYCData(void)
{

	
	//20160619测试，计算一次相角和FFT，共需要500us的时间
	CalcUIPhase();  //20170619封装为独立函数,计算两元件电压电流的相位差，现在电压电流的相位差是通过基波的实部和，虚部和计算的，也可以通过单相的有功功率和无功功率进行计算	

	CalcPQTwo_FFT(&AnalogUa,&AnalogUb,&AnalogUc,&AnalogIap,&AnalogIbp,&AnalogIcp);    //20170619,使用407的DSP库中的快速FFT算法，计算1-15次谐波的有功功率和无功功率。         

	CalcYCData.CalcCount++;													//数据平均的计数加1						
	if(CalcYCData.CalcCount >= CalcYCData.TotalAverageCount)				//数据平均，防止跳变，20ms*25=500ms计算一次平均值
	{		
		//20160614测试，计算25次平均值和功率，共需要65us的时间
        CalcYCData.CalcCount=0;
		CalcYCAverValue();   											//遥测平均值计算
		GetIntAllYcValFromFloatAllYcVal2();       							//运行状态,由浮点二次全遥测值得到定点全遥测值		
		GetFloatAllYcVal2FromFloatAllYcAnalogVal(&FloatAllYcAnalogVal); 
		
	}  	
}



/**********************************************************************
//函数名称： AllYCHandle
//函数功能： 全遥测处理
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void AllYCHandle(void)
{	
    //全遥测计算	
    if(CalcYCData.CalcFlag == 1)
    {
        CalcAllYCData();  		//全遥测计算
        
        CalcYCData.CalcFlag=0; 	//全遥测计算标志清0	
    }
    
    //参数修改处理
    if(g_ParaChangeFlag.CoeffPara == 1)
    {
        AllYcParaPowerOnInit();
        g_ParaChangeFlag.CoeffPara = 0;
    }
}


/**********************************************************************
//函数名称： GetInstantaneousData
//函数功能： 获取遥测数据
//输入参数： 
//输出参数： 
//返回值：数据
//开发者及日期：
//更改记录： 
**********************************************************************/
FloatAllYcUnionType GetInstantaneousData(void)
{        
    return FloatAllYcVal2;
}



/* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
*    函数原型: void Get_K_For_Calc_FloatAllYcVal(void)
*    功    能: 根据变比和量程配置得到计算浮点全遥测值所需的系数	
*    入口说明: 无
*    出口返回: 无
*    另    注: 
* * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */
void Get_K_For_Calc_FloatAllYcVal(void)
{
#if 0
	//码值转换为实际数值时，需要乘的系数
	K_ForFloatAllYc.Udc1  = 300.0f / YC_MAX_CODEVALUE;     	//
	K_ForFloatAllYc.Udc2  = 30.0f / YC_MAX_CODEVALUE;     	// 
	
	K_ForFloatAllYc.Cos   = 0.00003051850947f;     							//1/32767	
	K_ForFloatAllYc.Freq  = 0.00173955504013f;      						//57/32767，频率57Hz对应满度值
	K_ForFloatAllYc.Angle = 0.010986663411358f;    							//360/32767
	
	//实际数值转换为码值时，需要乘的系数
	K_ForFixValChange.Udc1_Coefficient = YC_MAX_CODEVALUE / 300.0f; 
	K_ForFixValChange.Udc2_Coefficient = YC_MAX_CODEVALUE / 30.0f;
	K_ForFixValChange.Cos_Coefficient  = (YC_MAX_CODEVALUE/1.0f);
	K_ForFixValChange.F_Coefficient    = 574.859649122807f;     			//32767/57，频率范围43-57Hz
	K_ForFixValChange.Angle_Coefficient= (YC_MAX_CODEVALUE/360.0f);
	
//	K_ForAllYcHighLowTemperatureTest.Ix = 1.0f;   							//高低温补偿系数赋初值1.0f。    			
//	K_ForAllYcHighLowTemperatureTest.I0 = 1.0f;   
//	K_ForAllYcHighLowTemperatureTest.Ux = 1.0f;       			
//	K_ForAllYcHighLowTemperatureTest.U0 = 1.0f; 
	
	//20170225，王东换测试发现：有流定值用55的码值，当零漂K值设置为0000时，加着继电保护测试仪，零漂值能到0.87，而且采样的每次码值很有可能大于55就清0失压计时了，失压分闸动作时间很不稳定，有时几秒有时10几秒20多秒才动作。
	K_ForFloatAllYc.YLDZ   = 136;      										//((32767/12)*0.05)=136，额定值的0.05是有流定值，20是过载倍数，小于有流定值认为无流，大于有流定值认为有流	
	K_ForFloatAllYc.JLSDDZ = 3277;  										//(32767*0.1)=3277，电压满量程的0.1倍是交流失电定值，小于定值认为交流失电	
	
	K_ForFloatAllYc.Ux   	= (g_MaxSampleValue.MaxSampleValue_Ux / YC_MAX_CODEVALUE);  				//380V/32767
//	K_ForFloatAllYc.Ux_BB 	= g_AllParam.AllRunParam.ComonRunParam.Primary_Ux/g_AllParam.AllRunParam.ComonRunParam.Secondary_Ux; 		//计算变比		
	K_ForFixValChange.Ux_Coefficient = (YC_MAX_CODEVALUE / g_AllParam.Development.MaxSampleValue_Ux);		//32767/380
	
	K_ForFloatAllYc.Ix 		= (g_AllParam.Development.MaxSampleValue_Ix / YC_MAX_CODEVALUE);    			//5(100A满度))(100A/32767))			 
	K_ForFloatAllYc.Ix_BB	= g_AllParam.AllRunParam.WallRunParam.Primary_Ix/g_AllParam.AllRunParam.WallRunParam.Secondary_Ix;					//计算变比		
	K_ForFixValChange.Ix_Coefficient = (YC_MAX_CODEVALUE / g_AllParam.Development.MaxSampleValue_Ix);		//32767/100
	
	K_ForFloatAllYc.PQ 		= (g_AllParam.Development.MaxSampleValue_Ux*g_AllParam.Development.MaxSampleValue_Ix*Sprt3)/YC_MAX_CODEVALUE;//满度(32767) 系数=(380*10*1.732)/32767，除以10.0f是保证功率在电流2倍过载时计算正确	
	K_ForFixValChange.P_Coefficient  = 1.0f/(Sprt3*YC_MAX_CODEVALUE);			//系数=1/(1.732*32767)
	

	
	if( ((Uint8)g_AllParam.Development.ZeroDrift_ChangeYc_Mode) == 0)    	//零漂死区表达方式：0-额定值系数,1-实际值
	{
		KValChangeYC.Ixp=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Ix*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix*K_ForFixValChange.Ix_Coefficient;
	
        if((Uint8)g_AllParam.WiringConfig.WJI0==1)
        {	
            KValChangeYC.I0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.I0*g_AllParam.AllRunParam.WallRunParam.Secondary_I0*K_ForFixValChange.I0_Coefficient;
        }	
        else 
        {
            KValChangeYC.I0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.I0*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix*K_ForFixValChange.Ix_Coefficient;
        }	
		
        KValChangeYC.Ux=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Ux*g_AllParam.AllRunParam.ComonRunParam.Secondary_Ux*K_ForFixValChange.Ux_Coefficient;
        KValChangeYC.U0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.U0*g_AllParam.AllRunParam.ComonRunParam.Secondary_U0*K_ForFixValChange.U0_Coefficient;
        //KValChangeYC.PQ=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.PQ*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix*
                        //g_AllParam.AllRunParam.ComonRunParam.Secondary_Ux*1.732f*K_ForFixValChange.P_Coefficient; 
          KValChangeYC.PQ=(g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.PQ*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix*
                        g_AllParam.AllRunParam.ComonRunParam.Secondary_Ux*YC_MAX_CODEVALUE/(g_AllParam.Development.MaxSampleValue_Ux*g_AllParam.Development.MaxSampleValue_Ix)); 
        KValChangeYC.Freq=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Freq*50.0f*K_ForFixValChange.F_Coefficient;
        KValChangeYC.Cos=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Cos*K_ForFixValChange.Cos_Coefficient;
        KValChangeYC.Udc1=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Udc1*220.0f*K_ForFixValChange.Udc1_Coefficient;
        KValChangeYC.Udc2=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Udc2*24.0f*K_ForFixValChange.Udc2_Coefficient;
        
        KValChangeYC.Angle = ( (g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Angle*360.0f)*K_ForFixValChange.Angle_Coefficient );	
		KValChangeYC.Temp  = ( (g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Temp*100.0f)*100.0f );
		//20180508，现在采集的是MCU的温度，温度范围0-150℃，因为定点的温度扩大了100倍，所以设置的死区需要乘以100：
		
		LPVal.IxpLP  = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Ix*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix)*K_ForFixValChange.Ix_Coefficient );  
		
		if((Uint8)g_AllParam.WiringConfig.WJI0==1)
		{	
		  LPVal.I0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.I0*g_AllParam.AllRunParam.WallRunParam.Secondary_I0)*K_ForFixValChange.I0_Coefficient );
		}
		else 
		{
           LPVal.I0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.I0*g_AllParam.AllRunParam.WallRunParam.Secondary_Ix)*K_ForFixValChange.Ix_Coefficient );
		}
			
		LPVal.UxLP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Ux*g_AllParam.AllRunParam.ComonRunParam.Secondary_Ux)*K_ForFixValChange.Ux_Coefficient );  	
		LPVal.U0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.U0*g_AllParam.AllRunParam.ComonRunParam.Secondary_U0)*K_ForFixValChange.U0_Coefficient );  	
		//LPVal.Udc1LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc1*220.0f)*K_ForFixValChange.Udc1_Coefficient );  		
		//LPVal.Udc2LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc2*24.0f)*K_ForFixValChange.Udc2_Coefficient );
		LPVal.Udc1LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc1*300.0f)*K_ForFixValChange.Udc1_Coefficient );  		
		LPVal.Udc2LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc2*30.0f)*K_ForFixValChange.Udc2_Coefficient );
	}
	else
	{
        KValChangeYC.Ixp=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Ix*K_ForFixValChange.Ix_Coefficient;
	
        if((Uint8)g_AllParam.WiringConfig.WJI0==1)
        {	
            KValChangeYC.I0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.I0*K_ForFixValChange.I0_Coefficient;
        }	
        else 
        {
        KValChangeYC.I0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.I0*K_ForFixValChange.Ix_Coefficient;
        }	
		
        KValChangeYC.Ux=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Ux*K_ForFixValChange.Ux_Coefficient;
        KValChangeYC.U0=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.U0*K_ForFixValChange.U0_Coefficient;
        KValChangeYC.PQ=(g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.PQ*YC_MAX_CODEVALUE/
                        (g_AllParam.Development.MaxSampleValue_Ux*g_AllParam.Development.MaxSampleValue_Ix*1.732f)); //20191231
        KValChangeYC.Freq=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Freq*K_ForFixValChange.F_Coefficient;
        KValChangeYC.Cos=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Cos*K_ForFixValChange.Cos_Coefficient;
        KValChangeYC.Udc1=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Udc1*K_ForFixValChange.Udc1_Coefficient;
        KValChangeYC.Udc2=g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Udc2*K_ForFixValChange.Udc2_Coefficient;
        
		KValChangeYC.Angle = ( (g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Angle)*K_ForFixValChange.Angle_Coefficient );	
		KValChangeYC.Temp  = ( (g_AllParam.AllRunParam.ComonRunParam.K_ChangeYc.Temp)*100.0f );
		//20180508，现在采集的是MCU的温度，温度范围0-150℃，因为定点的温度扩大了100倍，所以设置的死区需要乘以100：
		
		LPVal.IxpLP  = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Ix)*K_ForFixValChange.Ix_Coefficient );  
		
		if((Uint8)g_AllParam.WiringConfig.WJI0==1)
		{
		   LPVal.I0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.I0)*K_ForFixValChange.I0_Coefficient );
		}	
		else
		{
          LPVal.I0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.I0)*K_ForFixValChange.Ix_Coefficient );
			
		}
			
		LPVal.UxLP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Ux)*K_ForFixValChange.Ux_Coefficient );  	
		LPVal.U0LP 	 = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.U0)*K_ForFixValChange.U0_Coefficient );  	
		LPVal.Udc1LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc1)*K_ForFixValChange.Udc1_Coefficient );  		
		LPVal.Udc2LP = ( (g_AllParam.AllRunParam.ComonRunParam.ZeroDriftLimit.Udc2)*K_ForFixValChange.Udc2_Coefficient );	
	}
    
#endif
}


/**********************************************************************
//函数名称： AllYcParaInit
//函数功能： 参数初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void AllYcParaPowerOnInit(void)
{
    CoeffFloatParaStruct para;
    
    Para_GetFloatCoeff(&para);
    
    //通道系数
    g_Coeff.Ua = para.CoeffUa * 10000;
    g_Coeff.Ub = para.CoeffUb * 10000;
    g_Coeff.Uc = para.CoeffUc * 10000;
    g_Coeff.Iap = para.CoeffIa * 10000;
    g_Coeff.Ibp = para.CoeffIb * 10000;
    g_Coeff.Icp = para.CoeffIc * 10000;
    
    //满度值
    g_MaxSampleValue.MaxSampleValue_Ux = para.UMaxValue;
    g_MaxSampleValue.MaxSampleValue_Ix = para.IMaxValue;
    
    //CT变比
    g_CTRatio = (float)g_AllParameter.CommonPara.CTPrimary *1000 / g_AllParameter.CommonPara.CTSecond;
    
    //码值->实际值 的系数
    K_ForFloatAllYc.Ux   	= (g_MaxSampleValue.MaxSampleValue_Ux / YC_MAX_CODEVALUE);
    K_ForFloatAllYc.Ix 		= (g_MaxSampleValue.MaxSampleValue_Ix / YC_MAX_CODEVALUE) * g_CTRatio;
    K_ForFloatAllYc.PQ 		= (g_MaxSampleValue.MaxSampleValue_Ux * g_MaxSampleValue.MaxSampleValue_Ix * g_CTRatio * Sprt3) / YC_MAX_CODEVALUE;
    
    //实际值->码值 的系数
    K_ForFixValChange.Ux_Coefficient = (YC_MAX_CODEVALUE / g_MaxSampleValue.MaxSampleValue_Ux);
    K_ForFixValChange.Ix_Coefficient = (YC_MAX_CODEVALUE / (g_MaxSampleValue.MaxSampleValue_Ix * g_CTRatio));
    K_ForFixValChange.P_Coefficient  = 1.0f/(Sprt3*YC_MAX_CODEVALUE);

    //零漂
    LPVal.UxLP = 5 * K_ForFixValChange.Ux_Coefficient; //5V
    LPVal.IxpLP = 0.1 * K_ForFixValChange.Ix_Coefficient; //0.01A
    
    //CalcYCData
    CalcYCData.TotalAverageCount = 25; //25次
    CalcYCData.CutCount = ((CalcYCData.TotalAverageCount/2)-1);
    
}




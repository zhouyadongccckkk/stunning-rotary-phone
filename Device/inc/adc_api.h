#ifndef _ADC_API_H
#define _ADC_API_H


#include "datatype.h"


//************************************************************//
//硬件相关定义
//************************************************************//
//ADC采样通道
#define ADCCHANNEL_UA ADC_CHANNEL_11
#define ADCCHANNEL_UB ADC_CHANNEL_12
#define ADCCHANNEL_UC ADC_CHANNEL_13
#define ADCCHANNEL_IA ADC_CHANNEL_2
#define ADCCHANNEL_IB ADC_CHANNEL_1
#define ADCCHANNEL_IC ADC_CHANNEL_0


#define ADChanelNUM       6 	 //采样通道数

#define ADCDMAIap         2 	 //模拟量通道在DMA数组中的序号
#define ADCDMAIbp         1 	 //模拟量通道在DMA数组中的序号
#define ADCDMAIcp         0 	 //模拟量通道在DMA数组中的序号

#define ADCDMAUa          4 	 //模拟量通道在DMA数组中的序号
#define ADCDMAUb          3 	 //模拟量通道在DMA数组中的序号 
#define ADCDMAUc          5 	 //模拟量通道在DMA数组中的序号




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void ADCTimConfig(void);
extern void ADCDMAConfig(void);



#endif

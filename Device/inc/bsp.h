#ifndef _BSP_H
#define _BSP_H


#include "datatype.h"



//备注说明
//备份寄存器分配：  0-33保存电量， 41保存RTC标志


//************************************************************//
//硬件相关定义
//************************************************************//
//出口GPIO
#define EXPORT1_RCU RCU_GPIOA
#define EXPORT1_GPIO GPIOA
#define EXPORT1_PIN GPIO_PIN_8


//外部遥信GPIO
#define OUTYX1_RCU RCU_GPIOA
#define OUTYX1_GPIO GPIOA
#define OUTYX1_PIN GPIO_PIN_11

#define OUTYX2_RCU RCU_GPIOA
#define OUTYX2_GPIO GPIOA
#define OUTYX2_PIN GPIO_PIN_12

//运行灯
#define RUNLED_RCU RCU_GPIOC
#define RUNLED_GPIO GPIOC
#define RUNLED_PIN GPIO_PIN_10

//LORA指示灯
#define LORATXLED_RCU RCU_GPIOA
#define LORATXLED_GPIO GPIOA
#define LORATXLED_PIN GPIO_PIN_15



//************************************************************//
//宏定义
//************************************************************//
//出口相关宏定义
enum ExportNumList
{
    EXPORTNUM_1 = 0, //出口1
    EXPORTNUM_2 = 1, //出口2
    
};

enum ExprotCmdList
{
    EXPORTCMD_STOP = 0, //不输出
    EXPORTCMD_RUN = 1, //输出
    
};


//灯相关宏定义
enum LedTypeList
{
    LED_RUN = 0, //运行灯
    LED_LORATX = 1, //LORA指示灯
};
 
enum LedCmdList
{
    LEDCMD_STOP = 0, //灭
    LEDCMD_RUN = 1, //亮
    LEDCMD_REVERSE = 2,  //翻转
};

 

//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void BSPInit(void);

extern void FeedWatchdogProcess(void);

extern Uint16 ReadBackupReg(Uint8 regnum);
extern void WriteBackupReg(Uint8 regnum, Uint16 data);

extern Uint32 ReadOutYxInputState(void);
extern void ControlExport(Uint8 exportnum, Uint8 cmd);

extern void ControlLed(Uint8 ledtype, Uint8 cmd);





#endif

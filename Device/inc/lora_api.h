#ifndef _LORA_API_H
#define _LORA_API_H


#include "datatype.h"
#include "ringbuffer.h"


//************************************************************//
//硬件相关定义
//************************************************************//
#define LORA_POWER_RCU RCU_GPIOB
#define LORA_POWER_GPIO GPIOB
#define LORA_POWER_PIN GPIO_PIN_13

#define LORA_AUX_RCU RCU_GPIOB
#define LORA_AUX_GPIO GPIOB
#define LORA_AUX_PIN GPIO_PIN_12

#define LORA_M0_RCU RCU_GPIOE
#define LORA_M0_GPIO GPIOE
#define LORA_M0_PIN GPIO_PIN_14

#define LORA_M1_RCU RCU_GPIOE
#define LORA_M1_GPIO GPIOE
#define LORA_M1_PIN GPIO_PIN_15




//************************************************************//
//宏定义
//************************************************************//
//LORA电源命令
enum LoraPowerCmdList
{
    LORA_POWER_OFF = 0,
    LORA_POWER_ON = 1
};

//LORA模式管脚
enum LoraModePinList
{
    LORA_MODE_M0 = 0,
    LORA_MODE_M1 = 1
};

//LORA模式管脚命令
enum LoraModePinCmdList
{
    LORA_MODE_MX_LOW = 0,
    LORA_MODE_MX_HIGH = 1
};

//LORA的AUX状态
enum LoraAUXStateList
{
    LORA_AUX_BUSY = 0, //忙
    LORA_AUX_FREE = 1 //空闲
};




//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void LoraDeviceInit(void);
extern void LoraPowerControl(Uint8 cmd);
extern Uint8 LoraReadAUXState(void);
extern void LoraSetMxState(Uint8 mx, Uint8 cmd);
extern void LoraStartSendData(CUART *uartbuf);



#endif

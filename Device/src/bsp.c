#include "gd32f10x.h"
#include "bsp.h"
#include "at24cxx.h"
#include "rtc.h"
#include "rs485_api.h"
#include "lora_api.h"
#include "adc_api.h"





/**********************************************************************
//函数名称： Timer1ms_Config
//函数功能： 1ms定时器配置
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Timer1ms_Config(void)
{
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER2);

    timer_deinit(TIMER2);
    /* initialize TIMER init parameter struct */
    timer_struct_para_init(&timer_initpara);
    /* TIMER1 configuration */
    timer_initpara.prescaler         = 5399;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 19;  //经过调试，设置成19是1ms
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_init(TIMER2, &timer_initpara);

    nvic_irq_enable(TIMER2_IRQn, 2, 1);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    
    timer_enable(TIMER2);
}


/**********************************************************************
//函数名称： WatchdogInit
//函数功能： 看门狗初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void WatchdogInit(void)
{
    /* confiure FWDGT counter clock: 40KHz(IRC40K) / 64 = 0.625 KHz */
    fwdgt_config(1000, FWDGT_PSC_DIV64);  
    /* after 1.6 seconds to generate a reset */
    fwdgt_enable();
    
    //调试暂停时，停止看门狗计数
    DBG_CTL |= 0x100;
}


/**********************************************************************
//函数名称： FeedWatchdogProcess
//函数功能： 喂狗
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void FeedWatchdogProcess(void)
{
    fwdgt_counter_reload();
}


/**********************************************************************
//函数名称： BackupRegInit
//函数功能： 备份寄存器初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void BackupRegInit(void)
{
    /* PMU lock enable */
    rcu_periph_clock_enable(RCU_PMU);
    /* BKP clock enable */
    rcu_periph_clock_enable(RCU_BKPI);
    /* enable write access to the registers in backup domain */
    pmu_backup_write_enable();
}


/**********************************************************************
//函数名称： ReadBackupReg
//函数功能： 读备份寄存器
//输入参数： regnum:寄存器号，0-41
//输出参数： 
//返回值：value
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint16 ReadBackupReg(Uint8 regnum)
{
    Uint16 value;
    
    value = bkp_data_read((bkp_data_register_enum)regnum);
    
    return value;
}


/**********************************************************************
//函数名称： WriteBackupReg
//函数功能： 写备份寄存器
//输入参数： regnum:寄存器号，0-41，  data：数据
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void WriteBackupReg(Uint8 regnum, Uint16 data)
{
    bkp_data_write((bkp_data_register_enum)regnum, data);
}


/**********************************************************************
//函数名称： OutYXInit
//函数功能： 外部遥信初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void OutYXInit(void)
{
    //YX1
    rcu_periph_clock_enable(OUTYX1_RCU);    
    gpio_init(OUTYX1_GPIO, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ, OUTYX1_PIN);
    
    //YX2
    rcu_periph_clock_enable(OUTYX2_RCU);
    gpio_init(OUTYX2_GPIO, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ, OUTYX2_PIN);
}


/**********************************************************************
//函数名称： ReadOutYxInputState
//函数功能： 读外部遥信状态
//输入参数： 
//输出参数： 
//返回值：outyx:遥信状态, bit0-bit31:1-32号遥信
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint32 ReadOutYxInputState(void)
{
    Uint32 outyx = 0;
    
    outyx |= gpio_input_bit_get(OUTYX1_GPIO, OUTYX1_PIN);
    outyx |= gpio_input_bit_get(OUTYX2_GPIO, OUTYX2_PIN) << 1;
    
    return outyx;
}


/**********************************************************************
//函数名称： ExportInit
//函数功能： 出口初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ExportInit(void)
{
    rcu_periph_clock_enable(EXPORT1_RCU);
    
    //出口1
    gpio_init(EXPORT1_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, EXPORT1_PIN);
    gpio_bit_reset(EXPORT1_GPIO, EXPORT1_PIN);    
}
    

/**********************************************************************
//函数名称： ControlExport
//函数功能： 出口控制
//输入参数： exportnum：出口号，见定义ExportNumList，  cmd：命令见定义ExprotCmdList
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ControlExport(Uint8 exportnum, Uint8 cmd)
{
    switch(exportnum)
    {
        case EXPORTNUM_1:
        {
            if(cmd == EXPORTCMD_RUN)
            {
                gpio_bit_set(EXPORT1_GPIO, EXPORT1_PIN);
            }
            else if(cmd == EXPORTCMD_STOP)
            {
                gpio_bit_reset(EXPORT1_GPIO, EXPORT1_PIN);
            }            
            break;
        }
        case EXPORTNUM_2:
        {           
            break;
        }
        default:
            break;
    }
}


/**********************************************************************
//函数名称： LedInit
//函数功能： LED初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LedInit(void)
{
    //运行灯
    rcu_periph_clock_enable(RUNLED_RCU);       
    gpio_init(RUNLED_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, RUNLED_PIN);
    gpio_bit_set(RUNLED_GPIO, RUNLED_PIN);
    
    //P灯
    rcu_periph_clock_enable(LORATXLED_RCU);       
    gpio_init(LORATXLED_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LORATXLED_PIN);
    gpio_bit_set(LORATXLED_GPIO, LORATXLED_PIN);
}


/**********************************************************************
//函数名称： ControlLed
//函数功能： 控制LED
//输入参数： ledtype：LED类型，见定义LedTypeList， cmd：命令，见定义LedCmdList
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ControlLed(Uint8 ledtype, Uint8 cmd)
{
    Uint8 flag = 0; //操作标志
    Uint32 gpio = 0;
    Uint32 pin = 0;
    
    switch(ledtype)
    {
        case LED_RUN:
        {            
            gpio = RUNLED_GPIO;
            pin = RUNLED_PIN;
            flag = 1;
            break;
        }
        case LED_LORATX:
        {            
            gpio = LORATXLED_GPIO;
            pin = LORATXLED_PIN;
            flag = 1;
            break;
        }        
        default:
            break;
    }
    
    if(flag == 1)
    {
        if(cmd == LEDCMD_RUN)
        {
            gpio_bit_reset(gpio, pin);
        }
        else if(cmd == LEDCMD_STOP)
        {
            gpio_bit_set(gpio, pin);
        }
        else if(cmd == LEDCMD_REVERSE)
        {
            GPIO_OCTL(gpio) ^= pin;
        }
    }
}


/**********************************************************************
//函数名称： SetDebugMode
//函数功能： 设置仿真模式
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void SetDebugMode(void)
{
    //设置SWD模式
//    gpio_pin_remap_config(GPIO_SWJ_SWDPENABLE_REMAP, ENABLE);
    rcu_periph_clock_enable(RCU_AF);
    AFIO_PCF0 &= ~(0x00000007 << 24);
    AFIO_PCF0 |= (0x00000002 << 24);
}


/**********************************************************************
//函数名称： BSPInit
//函数功能： 初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void BSPInit(void)
{
    nvic_priority_group_set(NVIC_PRIGROUP_PRE3_SUB1);
    
    SetDebugMode();    
    WatchdogInit();
    
    ADCTimConfig();
    ADCDMAConfig();  
    
    RTCConfig();
    BackupRegInit(); 
    
    Eeprom_Init();    
    Rs485DeviceInit(); 
    LoraDeviceInit();
    
    OutYXInit();
    ExportInit();    
    LedInit();  
    
    Timer1ms_Config();
}





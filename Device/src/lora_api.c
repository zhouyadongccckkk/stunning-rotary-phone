#include "lora_api.h"
#include "gd32f10x.h"


/**********************************************************************
//函数名称： LoraDeviceInit
//函数功能： LORA初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraDeviceInit(void)
{
	  rcu_periph_clock_enable(RCU_GPIOE); 
    rcu_periph_clock_enable(RCU_GPIOB); 
    rcu_periph_clock_enable(RCU_USART2);    
    
    //GPIO配置
    gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_10);//TX
    gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_11);//RX
    
    //串口配置
    usart_deinit(USART2);
    usart_baudrate_set(USART2, 9600);
    usart_word_length_set(USART2, USART_WL_8BIT);
    usart_stop_bit_set(USART2, USART_STB_1BIT);
    usart_parity_config(USART2, USART_PM_NONE);
    usart_hardware_flow_rts_config(USART2, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(USART2, USART_CTS_DISABLE);
    usart_receive_config(USART2, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART2, USART_TRANSMIT_ENABLE);
    
    //中断配置
    nvic_irq_enable(USART2_IRQn, 0, 0);
    usart_interrupt_flag_clear(USART2, USART_INT_FLAG_RBNE);
    usart_interrupt_enable(USART2, USART_INT_RBNE);
    usart_interrupt_disable(USART2, USART_INT_TC);
    
    usart_enable(USART2);
    
    //POWER
    rcu_periph_clock_enable(LORA_POWER_RCU);
    gpio_init(LORA_POWER_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LORA_POWER_PIN);
    gpio_bit_reset(LORA_POWER_GPIO, LORA_POWER_PIN);
    
    //M0
    rcu_periph_clock_enable(LORA_M0_RCU);
    gpio_init(LORA_M0_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LORA_M0_PIN);
    gpio_bit_set(LORA_M0_GPIO, LORA_M0_PIN);
    
    //M1
    rcu_periph_clock_enable(LORA_M1_RCU);
    gpio_init(LORA_M1_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LORA_M1_PIN);
    gpio_bit_set(LORA_M1_GPIO, LORA_M1_PIN);
    
    //AUX    
    rcu_periph_clock_enable(LORA_AUX_RCU);
    gpio_init(LORA_AUX_GPIO, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ, LORA_AUX_PIN);
    
    rcu_periph_clock_enable(RCU_AF);
    nvic_irq_enable(EXTI10_15_IRQn, 2, 2);
    gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOB, GPIO_PIN_SOURCE_12);
    exti_init(EXTI_12, EXTI_INTERRUPT, EXTI_TRIG_RISING);
    exti_interrupt_flag_clear(EXTI_12);    
    
    
}


/**********************************************************************
//函数名称： LoraPowerControl
//函数功能： 控制LORA电源
//输入参数： cmd:LoraPowerCmdList
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraPowerControl(Uint8 cmd)
{
    if(cmd == LORA_POWER_ON)
    {
        gpio_bit_reset(LORA_POWER_GPIO, LORA_POWER_PIN);
    }
    else if(cmd == LORA_POWER_OFF)
    {
        gpio_bit_set(LORA_POWER_GPIO, LORA_POWER_PIN);
    }
}


/**********************************************************************
//函数名称： LoraReadAUXState
//函数功能： 读取AUX状态
//输入参数： 
//输出参数： 
//返回值：状态LoraAUXStateList
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 LoraReadAUXState(void)
{
    Uint8 state = LORA_AUX_FREE;  
    Uint8 n = 0;    
    
    //重复检测N次，都是1，则认为是1，否者认为是0
    for(n = 0; n < 20; n++)
    {
        if(gpio_input_bit_get(LORA_AUX_GPIO, LORA_AUX_PIN) != SET)
        {
            state = LORA_AUX_BUSY;
            break;
        }    
    }       
    
    return state;
}


/**********************************************************************
//函数名称： LoraSetMxState
//函数功能： 设置模式的Mx状态
//输入参数： mx: LoraModePinList;      cmd:LoraModePinCmdList 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraSetMxState(Uint8 mx, Uint8 cmd)
{
    switch(mx)
    {
        case LORA_MODE_M0:
        {
            if(cmd == LORA_MODE_MX_LOW)
            {
                gpio_bit_reset(LORA_M0_GPIO, LORA_M0_PIN);
            }
            else 
            {
                gpio_bit_set(LORA_M0_GPIO, LORA_M0_PIN);
            }
            break;
        }
        case LORA_MODE_M1:
        {
            if(cmd == LORA_MODE_MX_LOW)
            {
                gpio_bit_reset(LORA_M1_GPIO, LORA_M1_PIN);
            }
            else 
            {
                gpio_bit_set(LORA_M1_GPIO, LORA_M1_PIN);
            }
            break;
        }
        default:
            break;
    }
}


/**********************************************************************
//函数名称： LoraStartSendData
//函数功能： 开始发送数据
//输入参数： uartbuf: CUART结构体指针
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void LoraStartSendData(CUART *uartbuf)
{
    if(uartbuf->TxBuff.P_Read != uartbuf->TxBuff.P_Write)
    {
        usart_interrupt_flag_clear(USART2, USART_INT_FLAG_TC);
        
        uartbuf->SendState = TRUE;
        usart_data_transmit(USART2, uartbuf->TxBuff.Data[uartbuf->TxBuff.P_Read]);
        uartbuf->TxBuff.P_Read = RingBufferPointAddOne(uartbuf->TxBuff.P_Read, UART_DATA_BUFF_COUNT);
        usart_interrupt_enable(USART2, USART_INT_TC);
    }
}




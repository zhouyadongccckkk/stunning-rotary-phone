#include "rs485_api.h"
#include "gd32f10x.h"


/**********************************************************************
//函数名称： Rs485DeviceInit
//函数功能： 485初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Rs485DeviceInit(void)
{
    //串口RXTX
    rcu_periph_clock_enable(RCU_GPIOC);
  	rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_UART4);    
    
    //GPIO配置
    gpio_init(GPIOC, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);//TX
    gpio_init(GPIOD, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_2);//RX  
    
    //串口配置
    usart_deinit(UART4);
    usart_baudrate_set(UART4, 9600);
    usart_word_length_set(UART4, USART_WL_8BIT);
    usart_stop_bit_set(UART4, USART_STB_1BIT);
    usart_parity_config(UART4, USART_PM_NONE);
    usart_hardware_flow_rts_config(UART4, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(UART4, USART_CTS_DISABLE);
    usart_receive_config(UART4, USART_RECEIVE_ENABLE);
    usart_transmit_config(UART4, USART_TRANSMIT_ENABLE);
    
    //中断配置
    nvic_irq_enable(UART4_IRQn, 0, 0);
    usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
    usart_interrupt_enable(UART4, USART_INT_RBNE);
    usart_interrupt_disable(UART4, USART_INT_TC);
    
    usart_enable(UART4);
    
    //control
    rcu_periph_clock_enable(RS485_RXTX_RCU);
    gpio_init(RS485_RXTX_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, RS485_RXTX_PIN);
    gpio_bit_reset(RS485_RXTX_GPIO, RS485_RXTX_PIN);
}


/**********************************************************************
//函数名称： RS485SetTxRxMode
//函数功能： 设置发送接收模式
//输入参数： mode: RS485ModeList
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void RS485SetTxRxMode(Uint8 mode)
{
    switch(mode)
    {
        case RS485MODE_RX:
        {
            gpio_bit_reset(RS485_RXTX_GPIO, RS485_RXTX_PIN);
            break;
        }
        case RS485MODE_TX:
        {  
            gpio_bit_set(RS485_RXTX_GPIO, RS485_RXTX_PIN);
            break;
        }
        default:
            break;
    }
}


/**********************************************************************
//函数名称： RS485StartSendData
//函数功能： 开始发送数据
//输入参数： uartbuf: CUART结构体指针
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void RS485StartSendData(CUART *uartbuf)
{
    if(uartbuf->TxBuff.P_Read != uartbuf->TxBuff.P_Write)
    {
        usart_interrupt_flag_clear(UART4, USART_INT_FLAG_TC);
        
        uartbuf->SendState = TRUE;
        usart_data_transmit(UART4, uartbuf->TxBuff.Data[uartbuf->TxBuff.P_Read]);
        uartbuf->TxBuff.P_Read = RingBufferPointAddOne(uartbuf->TxBuff.P_Read, UART_DATA_BUFF_COUNT);
        usart_interrupt_enable(UART4, USART_INT_TC);
    }
}



#include "adc_api.h"
#include "gd32f10x.h"



//************************************************************//
//外部全局函数
//************************************************************//
extern Uint16 ADC_ConvertedValue[ADChanelNUM];      //DMA缓冲区



/**********************************************************************
//函数名称： ADCTimConfig
//函数功能： ADC定时器配置
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ADCTimConfig(void)
{    
    timer_parameter_struct timer_initpara;

    rcu_periph_clock_enable(RCU_TIMER1);

    timer_deinit(TIMER1);
    /* initialize TIMER init parameter struct */
    timer_struct_para_init(&timer_initpara);
    /* TIMER1 configuration */
    timer_initpara.prescaler         = 53;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 624;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_init(TIMER1, &timer_initpara);

    nvic_irq_enable(TIMER1_IRQn, 1, 1);
    timer_interrupt_enable(TIMER1, TIMER_INT_UP);
    timer_enable(TIMER1);
}


/**********************************************************************
//函数名称： ADCDMAConfig
//函数功能： ADCDMA配置
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void ADCDMAConfig(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_ADC0);
    rcu_periph_clock_enable(RCU_DMA0);
    
    rcu_adc_clock_config(RCU_CKADC_CKAPB2_DIV8);
    
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
    gpio_init(GPIOA, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
    
    gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
    gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
    gpio_init(GPIOC, GPIO_MODE_AIN, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
    
    
    /* ADC_DMA_channel configuration */
    dma_parameter_struct dma_data_parameter;
    
    /* ADC DMA_channel configuration */
    dma_deinit(DMA0, DMA_CH0);
    
    /* initialize DMA single data mode */
    dma_data_parameter.periph_addr  = (uint32_t)(&ADC_RDATA(ADC0));
    dma_data_parameter.periph_inc   = DMA_PERIPH_INCREASE_DISABLE;
    dma_data_parameter.memory_addr  = (uint32_t)(&ADC_ConvertedValue);
    dma_data_parameter.memory_inc   = DMA_MEMORY_INCREASE_ENABLE;
    dma_data_parameter.periph_width = DMA_PERIPHERAL_WIDTH_16BIT;
    dma_data_parameter.memory_width = DMA_MEMORY_WIDTH_16BIT;  
    dma_data_parameter.direction    = DMA_PERIPHERAL_TO_MEMORY;
    dma_data_parameter.number       = ADChanelNUM;
    dma_data_parameter.priority     = DMA_PRIORITY_HIGH;
    dma_init(DMA0, DMA_CH0, &dma_data_parameter);
    dma_circulation_disable(DMA0, DMA_CH0);
    
    nvic_irq_enable(DMA0_Channel0_IRQn, 0, 0);
    dma_interrupt_enable(DMA0, DMA_CH0, DMA_INT_FTF);
  
    /* enable DMA channel */
    dma_channel_enable(DMA0, DMA_CH0);
    
    /* reset ADC */
    adc_deinit(ADC0);
    /* ADC mode config */
    adc_mode_config(ADC_MODE_FREE);
    /* ADC contineous function enable disable*/
    adc_special_function_config(ADC0, ADC_CONTINUOUS_MODE, DISABLE);
    /* ADC scan mode enable */
    adc_special_function_config(ADC0, ADC_SCAN_MODE, ENABLE);
    /* ADC data alignment config */
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
    /* ADC channel length config */
    adc_channel_length_config(ADC0, ADC_REGULAR_CHANNEL, ADChanelNUM);
 
    /* ADC regular channel config */
    adc_regular_channel_config(ADC0, 2, ADCCHANNEL_IA, ADC_SAMPLETIME_55POINT5);
    adc_regular_channel_config(ADC0, 1, ADCCHANNEL_IB, ADC_SAMPLETIME_55POINT5);
    adc_regular_channel_config(ADC0, 0, ADCCHANNEL_IC, ADC_SAMPLETIME_55POINT5);
    adc_regular_channel_config(ADC0, 4, ADCCHANNEL_UA, ADC_SAMPLETIME_55POINT5);
    adc_regular_channel_config(ADC0, 3, ADCCHANNEL_UB, ADC_SAMPLETIME_55POINT5);
    adc_regular_channel_config(ADC0, 5, ADCCHANNEL_UC, ADC_SAMPLETIME_55POINT5);
    
    /* ADC trigger config */
    adc_external_trigger_source_config(ADC0, ADC_REGULAR_CHANNEL, ADC0_1_2_EXTTRIG_REGULAR_NONE);
    adc_external_trigger_config(ADC0, ADC_REGULAR_CHANNEL, ENABLE);
    
    /* enable ADC interface */
    adc_enable(ADC0);
    
    /* ADC calibration and reset calibration */
    adc_calibration_enable(ADC0);

    /* ADC DMA function enable */
    adc_dma_mode_enable(ADC0);
//    /* ADC software trigger enable */
//    adc_software_trigger_enable(ADC0, ADC_REGULAR_CHANNEL);

}





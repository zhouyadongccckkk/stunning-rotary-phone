#ifndef _AT24CXX_H
#define _AT24CXX_H


#include "datatype.h"

//************************************************************//
//EEPROM类型宏定义
//************************************************************//
#define AT24C01		127
#define AT24C02		255
#define AT24C04		511
#define AT24C08		1023
#define AT24C16		2047
#define AT24C32		4095
#define AT24C64	    8191
#define AT24C128	16383
#define AT24C256	32767

#define EE_TYPE AT24C64


//************************************************************//
//硬件相关定义
//************************************************************//
#define IIC_SCL_RCU RCU_GPIOB
#define IIC_SCL_GPIO GPIOB
#define IIC_SCL_PIN GPIO_PIN_6

#define IIC_SDA_RCU RCU_GPIOB
#define IIC_SDA_GPIO GPIOB
#define IIC_SDA_PIN GPIO_PIN_7

#define IIC_SCL_HIGH() gpio_bit_set(IIC_SCL_GPIO, IIC_SCL_PIN)
#define IIC_SCL_LOW() gpio_bit_reset(IIC_SCL_GPIO, IIC_SCL_PIN)
#define IIC_SDA_HIGH() gpio_bit_set(IIC_SDA_GPIO, IIC_SDA_PIN)
#define IIC_SDA_LOW() gpio_bit_reset(IIC_SDA_GPIO, IIC_SDA_PIN)
#define IIC_SDA_READ() gpio_input_bit_get(IIC_SDA_GPIO, IIC_SDA_PIN)
#define SDA_IN() gpio_init(IIC_SDA_GPIO, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, IIC_SDA_PIN)
#define SDA_OUT() gpio_init(IIC_SDA_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, IIC_SDA_PIN)






//************************************************************//
//对外部提供的函数接口
//************************************************************//
extern void Eeprom_Init(void);
extern void Eeprom_ReadData(Uint32 startaddr, Uint8 *databuf, Uint16 datalen);
extern void Eeprom_WriteData(Uint32 startaddr, Uint8 *databuf, Uint16 datalen);




#endif

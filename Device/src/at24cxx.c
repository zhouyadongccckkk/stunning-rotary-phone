#include "at24cxx.h"
#include "gd32f10x.h"
#include "systick.h"



//初始化IIC
void IIC_Init(void)
{			
    rcu_periph_clock_enable(IIC_SCL_RCU);
    rcu_periph_clock_enable(IIC_SDA_RCU);
    
    gpio_init(IIC_SCL_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, IIC_SCL_PIN);
    gpio_init(IIC_SDA_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, IIC_SDA_PIN);
    
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
}
//产生IIC起始信号
void IIC_Start(void)
{
	SDA_OUT();     //sda线输出
	IIC_SDA_HIGH();	  	  
	IIC_SCL_HIGH();
	delay_us(4);
 	IIC_SDA_LOW();//START:when CLK is high,DATA change form high to low 
	delay_us(4);
	IIC_SCL_LOW();//钳住I2C总线，准备发送或接收数据 
}	  
//产生IIC停止信号
void IIC_Stop(void)
{
	SDA_OUT();//sda线输出
	IIC_SCL_LOW();
	IIC_SDA_LOW();//STOP:when CLK is high DATA change form low to high
 	delay_us(4);
	IIC_SCL_HIGH(); 
	IIC_SDA_HIGH();//发送I2C总线结束信号
	delay_us(4);							   	
}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
Uint8 IIC_Wait_Ack(void)
{
	Uint8 ucErrTime=0;
	SDA_IN();      //SDA设置为输入  
	IIC_SDA_HIGH();delay_us(1);	   
	IIC_SCL_HIGH();delay_us(1);	 
	while(IIC_SDA_READ())
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			IIC_Stop();
			return 1;
		}
	}
	IIC_SCL_LOW();//时钟输出0 	   
	return 0;  
} 
//产生ACK应答
void IIC_Ack(void)
{
	IIC_SCL_LOW();
	SDA_OUT();
	IIC_SDA_LOW();
	delay_us(2);
	IIC_SCL_HIGH();
	delay_us(2);
	IIC_SCL_LOW();
}
//不产生ACK应答		    
void IIC_NAck(void)
{
	IIC_SCL_LOW();
	SDA_OUT();
	IIC_SDA_HIGH();
	delay_us(2);
	IIC_SCL_HIGH();
	delay_us(2);
	IIC_SCL_LOW();
}					 				     
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void IIC_Send_Byte(Uint8 txd)
{                        
    Uint8 t;   
	SDA_OUT(); 	    
    IIC_SCL_LOW();//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              
        if((txd&0x80)>>7)
        {
            IIC_SDA_HIGH();
        }
        else
        {
            IIC_SDA_LOW();
        }
        txd<<=1; 	  
		delay_us(2);   //对TEA5767这三个延时都是必须的
		IIC_SCL_HIGH();
		delay_us(2); 
		IIC_SCL_LOW();	
		delay_us(2);
    }	 
} 	    
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
Uint8 IIC_Read_Byte(unsigned char ack)
{
	unsigned char i,receive=0;
	SDA_IN();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
        IIC_SCL_LOW(); 
        delay_us(2);
		IIC_SCL_HIGH();
        receive<<=1;
        if(IIC_SDA_READ())receive++;   
		delay_us(1); 
    }					 
    if (!ack)
        IIC_NAck();//发送nACK
    else
        IIC_Ack(); //发送ACK   
    return receive;
}


//在AT24CXX指定地址读出一个数据
//ReadAddr:开始读数的地址  
//返回值  :读到的数据
Uint8 AT24CXX_ReadOneByte(Uint16 ReadAddr)
{				  
	Uint8 temp=0;		  	    																 
    IIC_Start();  
	if(EE_TYPE>AT24C16)
	{
		IIC_Send_Byte(0XA0);	   //发送写命令
		IIC_Wait_Ack();
		IIC_Send_Byte(ReadAddr>>8);//发送高地址	    
	}else IIC_Send_Byte(0XA0+((ReadAddr/256)<<1));   //发送器件地址0XA0,写数据 	   
	IIC_Wait_Ack(); 
    IIC_Send_Byte(ReadAddr%256);   //发送低地址
	IIC_Wait_Ack();	    
	IIC_Start();  	 	   
	IIC_Send_Byte(0XA1);           //进入接收模式			   
	IIC_Wait_Ack();	 
    temp=IIC_Read_Byte(0);		   
    IIC_Stop();//产生一个停止条件	    
	return temp;
}
//在AT24CXX指定地址写入一个数据
//WriteAddr  :写入数据的目的地址    
//DataToWrite:要写入的数据
void AT24CXX_WriteOneByte(Uint16 WriteAddr,Uint8 DataToWrite)
{				   	  	    																 
    IIC_Start();  
	if(EE_TYPE>AT24C16)
	{
		IIC_Send_Byte(0XA0);	    //发送写命令
		IIC_Wait_Ack();
		IIC_Send_Byte(WriteAddr>>8);//发送高地址	  
	}else IIC_Send_Byte(0XA0+((WriteAddr/256)<<1));   //发送器件地址0XA0,写数据 	 
	IIC_Wait_Ack();	   
    IIC_Send_Byte(WriteAddr%256);   //发送低地址
	IIC_Wait_Ack(); 	 										  		   
	IIC_Send_Byte(DataToWrite);     //发送字节							   
	IIC_Wait_Ack();  		    	   
    IIC_Stop();//产生一个停止条件 
	delay_ms(10);	 
}


/**********************************************************************
//函数名称： Eeprom_Init
//函数功能： EEPROM初始化
//输入参数： 
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Eeprom_Init(void)
{
    IIC_Init();
}


/**********************************************************************
//函数名称： Eeprom_ReadData
//函数功能： 读数据
//输入参数： startaddr：起始地址， datalen:读取数据的长度
//输出参数： databuf：读取数据的BUF
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Eeprom_ReadData(Uint32 startaddr, Uint8 *databuf, Uint16 datalen)
{
    while(datalen)
	{
		*databuf++=AT24CXX_ReadOneByte(startaddr++);	
		datalen--;
	}
}


/**********************************************************************
//函数名称： Eeprom_WriteData
//函数功能： 写数据
//输入参数： startaddr:写数据的起始地址， databuf：待写数据的BUF, datalen:待写数据的长度
//输出参数： 
//返回值：
//开发者及日期：
//更改记录： 
**********************************************************************/
void Eeprom_WriteData(Uint32 startaddr, Uint8 *databuf, Uint16 datalen)
{
    while(datalen--)
	{
		AT24CXX_WriteOneByte(startaddr,*databuf);
		startaddr++;
		databuf++;
	}
}


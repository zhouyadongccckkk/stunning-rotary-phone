#include "rtc.h"
#include "gd32f10x.h"


//************************************************************//
//全局函数定义
//************************************************************//
TimeStructType temptime; //时间全局变量



//平年的月份日期表
Uint8 mon_table[12]={31,28,31,30,31,30,31,31,30,31,30,31};


/**********************************************************************
//函数名称： Check_TimeValide
//函数功能： 检查时间格式的有效性
//输入参数： timevalue:时间结构体
//输出参数： 
//返回值： TRUE:正确， FALSE:错误
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Check_TimeValide(TimeStructType timevalue)
{
    Uint8 flag = TRUE;
    Uint8 daysofmonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if((timevalue.Year > 99) || (timevalue.Month == 0) || (timevalue.Month > 12))
    {
        flag = FALSE;
    }
    
    if(((timevalue.Year%4==0) && (timevalue.Year%100!=0)) || timevalue.Year%400==0)
    {
		daysofmonth[1]=29;
    }
    if(timevalue.Day > daysofmonth[timevalue.Month - 1])
    {
        flag = FALSE;
    }
    
    if((timevalue.Hour > 23) || (timevalue.Minute > 59) || (timevalue.Second > 59) || (timevalue.Msecond > 999))
    {
        flag = FALSE;
    }    

    return flag;
}


/**********************************************************************
//函数名称： RTCConfig
//函数功能： RTC配置
//输入参数： 
//输出参数： 
//返回值： 
//开发者及日期：
//更改记录： 
**********************************************************************/
void RTCConfig(void)
{
    TimeStructType temptime = {0x00, 0x01, 0x01, 0x06, 0x00, 0x00, 0x00, 0x00, 0x0000};
    
    /* enable PMU and BKPI clocks */
    rcu_periph_clock_enable(RCU_BKPI);
    rcu_periph_clock_enable(RCU_PMU);
    /* allow access to BKP domain */
    pmu_backup_write_enable();
    
    if(bkp_data_read(BKP_RTCCONFIGFLAG) != RTCCONFIGFLAG)
    {

        /* reset backup domain */
        //bkp_deinit();

        /* enable LXTAL */
        rcu_osci_on(RCU_LXTAL);
        /* wait till LXTAL is ready */
        rcu_osci_stab_wait(RCU_LXTAL);
        
        /* select RCU_LXTAL as RTC clock source */
        rcu_rtc_clock_config(RCU_RTCSRC_LXTAL);

        /* enable RTC Clock */
        rcu_periph_clock_enable(RCU_RTC);

        /* wait for RTC registers synchronization */
        rtc_register_sync_wait();

        /* wait until last write operation on RTC registers has finished */
        rtc_lwoff_wait();

        /* enable the RTC second interrupt*/
        rtc_interrupt_enable(RTC_INT_SECOND);

        /* wait until last write operation on RTC registers has finished */
        rtc_lwoff_wait();

        /* set RTC prescaler: set RTC period to 1s */
        rtc_prescaler_set(32767);

        /* wait until last write operation on RTC registers has finished */
        rtc_lwoff_wait();
        
        //写初始时间
        RTC_WriteTime(temptime);
        
        bkp_data_write(BKP_RTCCONFIGFLAG, RTCCONFIGFLAG);
    }
}


/**********************************************************************
//函数名称： Is_Leap_Year
//函数功能： 闰年检查
//输入参数： year：年份
//输出参数： 
//返回值： TRUE:正确， FALSE:错误
//开发者及日期：
//更改记录： 
**********************************************************************/
Uint8 Is_Leap_Year(Uint16 year)
{			  
	if(year % 4 == 0) //必须能被4整除
	{ 
		if(year % 100 == 0) 
		{ 
			if(year % 400 == 0)
            {
                return TRUE;//如果以00结尾,还要能被400整除 	 
            }                
			else 
            {
                return FALSE;  
            }                
		}
        else 
        {
            return TRUE; 
        }            
	}
    else 
    {
        return FALSE;
    }        
}


/**********************************************************************
//函数名称： RTC_WriteTime
//函数功能： 设置时间
//输入参数： temptime:时间结构体
//输出参数： 
//返回值： TRUE：成功， FALSE：失败
//开发者及日期：
//更改记录： 
**********************************************************************/	  
Uint8 RTC_WriteTime(TimeStructType temptime)
{
    Uint16 baseyear = 2000;
    Uint16 t;
	Uint32 seccount=0;
    Uint16 syear;
    Uint8 smon, sday, hour, min, sec;
    
    //检查时间格式
    if(Check_TimeValide(temptime) != TRUE)
    {
        return FALSE;
    }
       
    //设置时间
    syear = baseyear + temptime.Year;
    smon = temptime.Month;
    sday = temptime.Day;
    hour = temptime.Hour;
    min = temptime.Minute;
    sec = temptime.Second;
    
	for(t=baseyear;t<syear;t++)	//把所有年份的秒钟相加
	{
		if(Is_Leap_Year(t))seccount+=31622400;//闰年的秒钟数
		else seccount+=31536000;			  //平年的秒钟数
	}
	smon-=1;
	for(t=0;t<smon;t++)	   //把前面月份的秒钟数相加
	{
		seccount+=(u32)mon_table[t]*86400;//月份秒钟数相加
		if(Is_Leap_Year(syear)&&t==1)seccount+=86400;//闰年2月份增加一天的秒钟数	   
	}
	seccount+=(u32)(sday-1)*86400;//把前面日期的秒钟数相加 
	seccount+=(u32)hour*3600;//小时秒钟数
    seccount+=(u32)min*60;	 //分钟秒钟数
	seccount+=sec;//最后的秒钟加上去   
    
    //写RTC
    rtc_counter_set(seccount);
    
    return TRUE;
}


/**********************************************************************
//函数名称： RTC_ReadTime
//函数功能： 读取时间
//输入参数： 
//输出参数： 
//返回值： 时间结构体
//开发者及日期：
//更改记录： 
**********************************************************************/
TimeStructType RTC_ReadTime(void)
{  
    Uint16 baseyear = 2000;    //从2000年开始     
    static Uint32 daycnt=0xFFFFFFFF;
	Uint32 timecount=0; 
	Uint32 temp=0;
	Uint16 temp1=0;    
    
    //读取寄存器数值
    timecount = rtc_counter_get();
    
    //转换   	  
 	temp=timecount/86400;   //得到天数(秒钟数对应的)
	if(daycnt!=temp)//超过一天了
	{	  
		daycnt=temp;
		temp1=baseyear;	
		while(temp>=365)
		{				 
			if(Is_Leap_Year(temp1))//是闰年
			{
				if(temp>=366)temp-=366;//闰年的秒钟数
				else {temp1++;break;}  
			}
			else temp-=365;	  //平年 
			temp1++;  
		}   
		temptime.Year=temp1-baseyear;//得到年份
		temp1=0;
		while(temp>=28)//超过了一个月
		{
			if(Is_Leap_Year(temptime.Year)&&temp1==1)//当年是不是闰年/2月份
			{
				if(temp>=29)temp-=29;//闰年的秒钟数
				else break; 
			}
			else 
			{
				if(temp>=mon_table[temp1])temp-=mon_table[temp1];//平年
				else break;
			}
			temp1++;  
		}
		temptime.Month=temp1+1;	//得到月份
		temptime.Day=temp+1;  	//得到日期 
	}
	temp=timecount%86400;     		//得到秒钟数   	   
	temptime.Hour=temp/3600;     	//小时
	temptime.Minute=(temp%3600)/60; 	//分钟	
	temptime.Second=(temp%3600)%60; 	//秒钟
    
      
    return temptime;
}


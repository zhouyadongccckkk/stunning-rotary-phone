#ifndef _DATATYPE_H
#define _DATATYPE_H


#include <stdint.h>
#include <string.h>



/*********************数据类型定义**********************/
#define TRUE 			1
#define FALSE 			0


typedef char             		int8;
typedef signed   short			int16;
typedef int            	    	int32;
typedef long long       		int64;     //20180222，实际测试验证了long long是8个字节，一个long是4个字节

typedef unsigned char    		Uint8;
typedef unsigned char    		uchar;
typedef unsigned short 			Uint16;
typedef unsigned int     		Uint32;
typedef unsigned long long  	Uint64;		//20180222，实际测试验证了long long是8个字节，一个long是4个字节
typedef float           		float32;
typedef long double     		float64;


typedef unsigned char    		uint8;
typedef unsigned short 			uint16;
typedef unsigned int     		uint32;

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;





#endif

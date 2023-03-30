#pragma once

#include <stdint.h>




typedef  uint8_t   byte;

typedef   int8_t   int8;
typedef  uint8_t  uint8;

typedef  int16_t  int16;
typedef uint16_t uint16;

typedef  int32_t  int32;
typedef uint32_t uint32;

typedef  int64_t  int64;
typedef uint64_t uint64;




typedef void proc;

typedef void generic;




#define null (0)




#ifndef __cplusplus
	typedef byte bool;
	#define true (1)
	#define false (0)
#endif




#define greater(first, second) (((first) > (second))?(first):(second))

#define less(first, second) (((first) < (second))?(first):(second))




#define elemsof(array) (sizeof(array) / sizeof(array[0]))




#define inlay inline

#define other default




typedef  float real32;

typedef double real64;




/*	C5: types "int" and "uint" have size of common/address registers.
	Here, in C, "sint" is equivalent of C5's "int".
*/
#if defined(_WIN64)
	typedef  int64 sint;
	typedef uint64 uint;
#else
	typedef  int32 sint;
	typedef uint32 uint;
#endif




#define readonly const

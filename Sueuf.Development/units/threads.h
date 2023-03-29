#pragma once

#include "generic.h"




typedef uint32 (*thread_function)(generic * argument);




/* WinNT.h: typedef PVOID HANDLE; */
typedef generic * thread_handle;




thread_handle thread_create(thread_function function, generic * argument = null);




/* Call it after exiting the thread */
bool thread_release(thread_handle thread);

#if !defined(infinite)
	/* WinBase.h: #define INFINITE 0xFFFFFFFF */
	#define infinite (0xFFFFFFFF)
#endif




/* infinite is not acceptable */
proc thread_sleep(const uint32 millis);




/* Yields execution to another thread */
proc thread_yield();




bool thread_wait(thread_handle thread, const uint32 millis = infinite, bool * timeout = null);




/*	WinBase:

		#define THREAD_PRIORITY_TIME_CRITICAL    THREAD_BASE_PRIORITY_LOWRT
		#define THREAD_PRIORITY_HIGHEST          THREAD_BASE_PRIORITY_MAX
		#define THREAD_PRIORITY_ABOVE_NORMAL    (THREAD_PRIORITY_HIGHEST-1)
		#define THREAD_PRIORITY_NORMAL           0
		#define THREAD_PRIORITY_BELOW_NORMAL    (THREAD_PRIORITY_LOWEST+1)
		#define THREAD_PRIORITY_LOWEST           THREAD_BASE_PRIORITY_MIN
		#define THREAD_PRIORITY_IDLE             THREAD_BASE_PRIORITY_IDLE

	WinNT.h:

		#define THREAD_BASE_PRIORITY_LOWRT   15
		#define THREAD_BASE_PRIORITY_MAX      2
		#define THREAD_BASE_PRIORITY_MIN    (-2)
		#define THREAD_BASE_PRIORITY_IDLE  (-15)
*/
enum thread_priority {
	time_critical =	(+15),
	highest =		(+2 ),
	above_normal =	(+1 ),
	normal =		( 0 ),
	below_normal =	(-1 ),
	lowest =		(-2 ),
	idle =			(-15)
};




bool thread_set_priority(const thread_priority priority);




// Возвращает ID вызвавшего потока
uint32 thread_get_id(bool executing_of_error = false);

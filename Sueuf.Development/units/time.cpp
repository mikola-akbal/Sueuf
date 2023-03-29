#define _CRT_SECURE_NO_WARNINGS
#include <time.h>

#include "generic.h"
#include "errors.h"
#include "time.h"

/* ucrt/corecrt.h: typedef __int64 __time64_t; */

/* Microsoft Visual Studio x86-64 */
#if defined(_M_AMD64)
	/* Realization in assembler module */
#else

extern "C"
bool
seconds_since_unix_epoch(uint64 * seconds)
{
	int64 result;

	/* ucrt/time.h: __time64_t __cdecl _time64(__time64_t * _Time); */
	result = _time64(null);

	if(result == (int64)(-1)){
		error_errno();
		error("seconds_since_unix_epoch() - error in _time64()");
		return false;
	}

	*seconds = (uint64)result;

	return true;
}

#endif




bool
milliseconds_since_unix_epoch(milli_seconds * milliseconds, bool executing_of_error)
{
	struct _timespec64 time_spec;

	int result = _timespec64_get(&time_spec, TIME_UTC);

	if (!result)
	{
		if (executing_of_error == false)
		{
			error_errno();

			error("milliseconds_since_unix_epoch(milliseconds *) - error in _timespec64_get()");
		}

		return false;
	}

	milliseconds->seconds = (uint64)time_spec.tv_sec;
	milliseconds->milliseconds = (uint32)time_spec.tv_nsec / 1000000;

	return true;
}




bool
milliseconds_since_unix_epoch(uint64 * milliseconds)
{
	milli_seconds nested;
	if(!milliseconds_since_unix_epoch(&nested)){
		error("milliseconds_since_unix_epoch(uint64 *) - error in milliseconds_since_unix_epoch(milli_seconds *)");
		return false;
	}

	*milliseconds  = nested.seconds * 1000;
	*milliseconds += nested.milliseconds;

	return true;
}




bool
nanoseconds_since_unix_epoch(nano_seconds * nanoseconds)
{
	struct _timespec64 time_spec;
	int result = _timespec64_get(&time_spec, TIME_UTC);
	if(!result){
		error_errno();
		error("nanoseconds_since_unix_epoch() - error in _timespec64_get()");
		return false;
	}

	nanoseconds->seconds = (uint64)time_spec.tv_sec;
	nanoseconds->nanoseconds = (uint32)time_spec.tv_nsec;

	return true;
}




bool
seconds_to_local_time(const uint64 seconds, time_fields * fields, bool executing_of_error)
{
	struct tm * structure;

	/* ucrt/time.h: struct tm * __cdecl _localtime64(__time64_t const * _Time); */
	structure = _localtime64((int64 *)&seconds);

	if (structure == null)
	{
		if (executing_of_error == false)
		{
			error_errno();

			error("seconds_to_local_time() - error in _localtime64()");
		}

		return false;
	}

	fields->second = structure->tm_sec;
	fields->minute = structure->tm_min;
	fields->hour = structure->tm_hour;
	fields->day = structure->tm_mday;
	fields->month = structure->tm_mon + 1;
	fields->year = structure->tm_year + 1900;

	return true;
}




bool
seconds_to_greenwich_time(const uint64 seconds, time_fields * fields)
{
	struct tm * structure;

	/* ucrt/time.h: struct tm * __cdecl _gmtime64(__time64_t const * _Time); */
	structure = _gmtime64((int64 *)&seconds);

	if(structure == null){
		error_errno();
		error("seconds_to_greenwich_time() - error in _gmtime64()");
		return false;
	}

	fields->second = structure->tm_sec;
	fields->minute = structure->tm_min;
	fields->hour = structure->tm_hour;
	fields->day = structure->tm_mday;
	fields->month = structure->tm_mon + 1;
	fields->year = structure->tm_year + 1900;

	return true;
}

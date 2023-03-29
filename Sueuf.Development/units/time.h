#pragma once

#include "generic.h"




typedef struct
{
	/* Generally 0-59, can be 60-61 for leap seconds */
	uint8 second;
	/* 0-59 */
	uint8 minute;
	/* 0-23 */
	uint8 hour;
	/* 1-31 */
	uint8 day;
	/* 1-12 */
	uint8 month;
	/* 1970-3000 */
	uint32 year;
} time_fields;




typedef struct
{
	uint64 seconds;
	uint32 nanoseconds;
} nano_seconds;




typedef struct
{
	uint64 seconds;
	uint32 milliseconds;
} milli_seconds;




/* Gives seconds since Unix Epoch (UTC 00:00:00 01.01.1970) */
extern "C" bool seconds_since_unix_epoch(uint64 * seconds);




/* Gives milliseconds since Unix Epoch (UTC 00:00:00 01.01.1970) */
bool milliseconds_since_unix_epoch(milli_seconds * milliseconds, bool executing_of_error = false);

bool milliseconds_since_unix_epoch(uint64 * milliseconds);




/* Gives nanoseconds since Unix Epoch (UTC 00:00:00 01.01.1970) */
bool nanoseconds_since_unix_epoch(nano_seconds * nanoseconds);




/* Converts seconds since Unix Epoch to local time fields */
bool seconds_to_local_time(const uint64 seconds, time_fields * fields, bool executing_of_error = false);




/* The same for Greenwich Mean Time */
bool seconds_to_greenwich_time(const uint64 seconds, time_fields * fields);

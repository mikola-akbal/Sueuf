#pragma once

#include "generic.h"
#include "sueuf.h"

/*	Simple realization of ini-files:

	1) files MUST be in SUEUF format;
	2) section names MUST be without whitespaces between section name and brackets: [section];
	3) symbols "[" and "]" are special and can be used only to markup sections;
	4) key name MUST be preceded by "\r\n";
	5) immediately after key name MUST be sign "=" (without whitespaces);
	6) everything after "=" is key value until \r\n or end of file.

*/

/* Return null-terminated strings */

/* value_buffer_length - in bytes */
bool ini_read(const wchar_t * path, const byte * section, const byte * key, byte * value, const uint value_buffer_length);
/* value_buffer_length - in symbols wchar_t */
bool ini_read(const wchar_t * path, const byte * section, const byte * key, wchar_t * value, const uint value_buffer_length);
bool ini_write(const wchar_t * path, const byte * section, const byte * key, const byte * value);
bool ini_write(const wchar_t * path, const byte * section, const byte * key, const wchar_t * value);
bool ini_read_uint32(const wchar_t * path, const byte * section, const byte * key, uint32 * value);
bool ini_write_uint32(const wchar_t * path, const byte * section, const byte * key, const uint32 value);
bool ini_read_ipv4(const wchar_t * path, const byte * section, const byte * key, uint32 * address);

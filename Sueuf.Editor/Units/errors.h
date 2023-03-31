#pragma once

#include "generic.h"




extern "C" proc error(const char * message);




proc error(const char * message0, const char * message1);

proc error(const char * message0, const char * message1, const char * message2);




proc error(const wchar_t * message);

proc error(const wchar_t * message0, const wchar_t * message1);

proc error(const wchar_t * message0, const wchar_t * message1, const wchar_t * message2);

proc error(const wchar_t * message0, const wchar_t * message1, const wchar_t * message2, const wchar_t * message3);

proc error(const wchar_t * message0, const wchar_t * message1, const wchar_t * message2, const wchar_t * message3, const wchar_t * message4);

proc error(const wchar_t * message0, const wchar_t * message1, const wchar_t * message2, const wchar_t * message3, const wchar_t * message4, const wchar_t * message5);




proc error_uint64(const char * string, const uint64 value);

proc error_uint64(const wchar_t * string, const uint64 value);




proc error_hexadecimal(const char * string, const uint64 value);

proc error_real64(const char * string, const real64 value);

proc error_memory(const char * string, const byte * memory, const uint length);

extern "C" proc error_errno();

proc error_last();

proc error_code(uint32 code);

extern "C" proc error_wsa();

proc error_common_dialog();

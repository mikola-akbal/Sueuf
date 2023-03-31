#pragma once

#include "generic.h"




/// <summary>
/// Кодировка символов
/// </summary>
enum symbol_encoding
{
	/// <summary>
	/// SUEUF - Simple Unique Extensible Unicode Format
	/// </summary>
	encoding_sueuf,




	/// <summary>
	/// UTF-16 LE - Intel byte order ("little-endian"), Microsoft wchar_t
	/// </summary>
	encoding_utf16_le,

	/// <summary>
	/// Microsoft wchar_t - UTF-16 LE - Intel byte order ("little-endian")
	/// </summary>
	encoding_microsoft_wchar_t = encoding_utf16_le,




	/// <summary>
	/// char в языке C
	/// </summary>
	encoding_char,




	/// <summary>
	/// UTF-8
	/// </summary>
	encoding_utf8
};




/// <summary>
/// Converts from char (US-ASCII, 0x00 - 0x7F) to wchar_t.
/// output_length - length of output buffer in symbols.
/// If output buffer is not enough, converts so much symbols as possible, and returns false.
/// If non US - ASCII symbol found (0x80 - 0xFF) sets bit 7 of this symbol to zero, on finish returns false.
/// In case of symbol 0x80, it is replaced by space - for avoiding string break.
/// Always (if output_buffer_length > 0) null - terminates output string.
/// </summary>
bool convert_char_to_wchar_t(const char * input, wchar_t * output, const uint output_buffer_length);




/// <summary>
/// Converts from wchar_t to char (US-ASCII, 0x00 - 0x7F).
/// output_length - length of output buffer in bytes.
/// If output buffer is not enough, converts so much symbols as possible, and returns false.
/// If non US - ASCII symbol found (code > 0x7F) sets bit 7 and higher to zero, on finish returns false.
/// If low 7 bits are zero, symbol is replaced by space - for avoiding string break.
/// Always (if output_buffer_length > 0) null - terminates output string.
/// </summary>
bool convert_wchar_t_to_char(const wchar_t * input, char * output, const uint output_buffer_length);




/// <summary>
/// Normalizes char string to UTF-8 (clearing bit 7 for all bytes in string).
/// Written correctly char string - with US - ASCII symbols(codes 0x00...0x7F) - is ready for using as UTF - 8 string
/// without preparing.This function ensures that string is correct exactly.
/// Uncorrect symbol 0x80 is replaced by space - for avoiding string breaking.
/// </summary>
proc normalize_char_to_utf8(char * string, bool executing_of_error = false);




/// <summary>
/// Converts UTF-16 LE (Microsoft wchar_t) to UTF-8 string. output_buffer_length - in bytes.
/// If output buffer is not enough, converts so much symbols as possible, and returns false.
/// If corrupted surrogate pair found omits it, on finish returns false.
/// Always (if output_buffer_length > 0) null - terminates output string.
/// </summary>
bool convert_utf_16_le_to_utf8(const wchar_t * input, byte * output, const uint output_buffer_length, bool executing_of_error = false);




/// <summary>
/// Возвращает длину строки UTF-8 в байтах
/// </summary>
uint utf8_length_in_bytes(const char * UTF8String);




/// <summary>
/// Appends wchar_t string securely. Returns true if everything is OK.
/// If destination buffer is too small, appends much symbols as possible, and returns false.
/// Always null - terminates string (if wcslen(destination) < destination_buffer_length).
/// </summary>
bool wchar_t_append(wchar_t * destination, const uint destination_buffer_length, const wchar_t * append, bool executing_of_error = false);




/// <summary>
/// Appends char string securely. Returns true if everything is OK.
/// If destination buffer is too small, appends much symbols as possible, and returns false.
/// Always null - terminates string (if strlen(destination) < destination_buffer_length).
/// </summary>
bool char_append(char * destination, const uint destination_buffer_length, const char * append, bool executing_of_error = false);




/// <summary>
/// Searches for memory in memory. Returns pointer if block is found, null otherwise.
/// </summary>
extern "C" byte * memory_search(readonly byte * memory, readonly uint memory_length, readonly byte * readonly search, readonly uint search_length);




extern "C" uint16 swap16(const uint16 value);
extern "C" uint32 swap32(const uint32 value);
extern "C" uint64 swap64(const uint64 value);

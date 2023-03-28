// This code is submitted to public domain by author - Mikola Akbal̆, 2023

#pragma once

#include <stddef.h>

#include "generic.h"




/*	SUEUF - Simple Unique Extensible Unicode Format:

	Every not-last byte in a symbol has highest bit set to 1; in the last byte it is set to 0:

	| 1xxxxxxx | 1xxxxxxx | ... | 1xxxxxxx | 0xxxxxxx |

	It can be extended to any length of symbols. In this realization 32-bit unsigned integer is used to operate
	with symbol code. In a future it can be extended to integer of bigger length.

	Network byte order: high-order byte is in a first cell of memory.

	Payload (7 bits "xxxxxxx") of first byte in sequence MUST be always non-zero.

	This encoding is equal to ASCII for symbols with code length up to 7 bits - like UTF-8.

	In comparison with UTF-8:
		1) it is more economic even for two-bytes symbols (14 bits of payload instead 11);
		2) algorithm is simple;
		3) it can be extended without any problems of compatibility with already written strings.

	null-termination of SUEUF string does the same single null byte.

	Checking for null-termination is a little bit more complicated. Single zero byte can be last byte of
	multibyte SUEUF symbol sequence. So, you have to check previous byte - it has to be with 0 in highest bit.
	Or it can be first byte of string.

	To ensure null-terminating of input (indeterminant) SUEUF string you should put 2 (two) null bytes after
	string.

	Word [SUEUF] is sound of relief.
*/




/// <summary>
/// Let's set base size of type "sueuf" to one byte
/// </summary>
typedef byte sueuf;




/// <summary>
/// Returns length of SUEUF-string in bytes
/// </summary>
extern "C" uint sueuf_length_in_bytes(const sueuf * string);




/// <summary>
/// Returns length of SUEUF-string in symbols
/// </summary>
extern "C" uint sueuf_length_in_symbols(const sueuf * string);




/// <summary>
/// Converts SUEUF string to UTF-16 LE (Microsoft wchar_t). output_buffer_length - in wchar_t symbols.
/// If output buffer is not enough, converts so much symbols as possible, and returns false.
/// If corrupted SUEUF symbol found omits it, on finish returns false.
/// Always(if output_buffer_length > 0) null - terminates output string.
/// </summary>
bool convert_sueuf_to_utf_16_le(const sueuf * input, wchar_t * output, const uint output_buffer_length);




/// <summary>
/// Converts UTF-16 LE (Microsoft wchar_t) to SUEUF string. output_buffer_length - in bytes.
/// If output buffer is not enough, converts so much symbols as possible, and returns false.
/// If corrupted surrogate pair found omits it, on finish returns false.
/// Always(if output_buffer_length > 0) null - terminates output string.
/// </summary>
bool convert_utf_16_le_to_sueuf(const wchar_t * input, sueuf * output, const uint output_buffer_length);




/// <summary>
/// Normalizes char string to SUEUF (clearing bit 7 for all bytes in string).
/// Written correctly char string - with US - ASCII symbols(codes 0x00...0x7F) - is ready for using as SUEUF string
/// without preparing.This function ensures that string is correct exactly.
/// Uncorrect symbol 0x80 is replaced by space - for avoiding string breaking.
/// </summary>
proc normalize_char_to_sueuf(char * string);




/// <summary>
/// Appends SUEUF string securely. Returns true if everything is OK.
/// If destination buffer is too small, appends much symbols as possible, and returns false.
/// Always null - terminates string(if sueuf_length_in_bytes(destination) < destination_buffer_length).
/// </summary>
bool sueuf_append(sueuf * destination, const uint destination_buffer_length, const sueuf * append);




/// <summary>
/// Searches SUEUF string in SUEUF string.
/// Returns pointer if found, null otherwise.Search respects multibyte symbol sequence wholeness -
/// symbols are not breaked, search gives pointers only to FIRST byte of multibyte sequence.
/// </summary>
sueuf * sueuf_search(const sueuf * string, const sueuf * search);

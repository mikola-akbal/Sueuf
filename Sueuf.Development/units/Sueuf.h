// This code is submitted to public domain by author - Mikola Akbal̆, 2023

#pragma once

#include <stddef.h>

#include "generic.h"




/*	SUEUF - Simple Unique Extensible Unicode Format:

	Every non-last byte in a symbol sequence has highest bit set to 1; in the last byte it is set to 0:

	| 1xxxxxxx | 1xxxxxxx | ... | 1xxxxxxx | 0xxxxxxx |

	There is no limit on symbol sequence length. In this realization 32-bit unsigned integer is used to operate
	with symbol code. In a future it can be extended to 64-bit integer or longer.

	Network byte order: highest byte is in the first cell of memory.

	Low 7 bits ("xxxxxxx") of Sueuf byte is called "payload".

	Payload of first byte in Sueuf symbol multibyte sequence MUST always be non-zero.
	That is necessary for the most compact presentation of symbol code.
	That is necessary for estimating the actual length of symbol code in algorithm.

	This encoding is equal to ASCII for symbols with code length up to 7 bits - UTF-8 has the same.

	In comparison with UTF-8:

		1) Sueuf is more economic even for two-bytes symbols (14 bits of payload instead 11 in UTF-8);

		2) Sueuf algorithm is simple;

		3) Sueuf symbols can be extended without any problems of compatibility with already written strings.
		   There is no need of creating new encoding when space of UTF-8 will be out.

	null-termination of Sueuf string does the same single zero byte.

	Checking for null-termination is a little bit more complicated. Single zero byte can be last byte of
	multibyte Sueuf symbol sequence. So, you have to check previous byte - it must have 0 in the highest bit.
	Or it can be first byte of the string.

	To ensure null-termination of undetermined input Sueuf string you should put 2 (two) zero bytes after
	string.

	Word [Sueuf] is sound of relief. That means simplification of Unicode encoding.
*/




/// <summary>
/// Returns length of Sueuf-string in bytes not including null-terminating character
/// </summary>
/// 
/// <remarks>
/// Sueuf_String must point on first byte of symbol sequence,
/// or else algorithm can return wrong value.
/// </remarks>
extern "C" uint Sueuf_Length_In_Bytes(readonly byte * readonly Sueuf_String);




/// <summary>
/// Returns length of Sueuf-string in symbols
/// </summary>
/// 
/// <remarks>
/// Sueuf_String must point on first byte of symbol sequence,
/// or else algorithm can return wrong value.
/// </remarks>
extern "C" uint Sueuf_Length_In_Symbols(readonly byte * readonly Sueuf_String);




/// <summary>
/// Converts Sueuf string to UTF-16 LE (Microsoft wchar_t).
/// 
/// Output_Buffer_Length - in wchar_t symbols.
/// 
/// If Output_Buffer is not enough, converts much symbols as possible, and returns false.
/// 
/// If corrupted Sueuf symbol is found - omits it, on finish returns false.
/// 
/// Always (if Output_Buffer_Length > 0) null-terminates output string.
/// </summary>
bool Convert_Sueuf_To_Utf_16_Le(readonly byte * readonly Input_Sueuf_String, wchar_t * readonly Output_Wchar_T_Buffer, readonly uint Output_Buffer_Length);




/// <summary>
/// Converts UTF-16 LE (Microsoft wchar_t) to Sueuf string.
/// 
/// Output_Buffer_Length - in bytes.
/// 
/// If Sueuf_Output_Buffer is not enough, converts so much symbols as possible, and returns false.
/// 
/// If corrupted surrogate pair is found - omits it, on finish returns false.
/// 
/// Always (if Output_Buffer_Length > 0) null-terminates output string.
/// </summary>
bool Convert_Utf_16_Le_To_Sueuf(readonly wchar_t * readonly Input_Wchar_T_String, byte * readonly Sueuf_Output_Buffer, readonly uint Output_Buffer_Length);




/// <summary>
/// Converts Sueuf string to UTF-8.
/// 
/// Output_Buffer_Length - in bytes.
/// 
/// If Output_Buffer is not enough, converts much symbols as possible, and returns false.
/// 
/// If corrupted Sueuf symbol is found - omits it, on finish returns false.
/// 
/// Always (if Output_Buffer_Length > 0) null-terminates output string.
/// </summary>
bool Convert_Sueuf_To_Utf_8(readonly byte * readonly Input_Sueuf_String, byte * readonly Output_Utf_8_Buffer, readonly uint Output_Buffer_Length);




/// <summary>
/// Normalizes char string to Sueuf (clearing bit 7 for all bytes in string).
/// 
/// Written correctly char string - with US-ASCII symbols (codes 0x00...0x7F) -
/// is ready for using as Sueuf string without preparing.
/// 
/// This function ensures that string is correct exactly.
/// 
/// Uncorrect symbol 0x80 is replaced by space - for avoiding string breaking.
/// </summary>
proc Normalize_Char_To_Sueuf(char * readonly String);




/// <summary>
/// Appends Sueuf string securely.
/// 
/// Destination_Buffer_Length - in bytes.
/// 
/// Returns true if everything is OK.
/// 
/// If destination buffer is too small, appends much symbols as possible, and returns false.
/// 
/// Always null-terminates string (if Sueuf_Length_In_Bytes(Sueuf_Destination) < Destination_Buffer_Length).
/// </summary>
bool Sueuf_Append(byte * readonly Sueuf_Destination, readonly uint Destination_Buffer_Length, readonly byte * readonly Sueuf_Append);




/// <summary>
/// Searches Sueuf string in Sueuf string.
/// 
/// Returns pointer if found, null otherwise.
/// 
/// Search respects multibyte symbol sequence wholeness -
/// symbols are not breaked, search gives pointers only to first byte of multibyte sequence.
/// </summary>
byte * Sueuf_Search(readonly byte * readonly Sueuf_String, readonly byte * readonly Sueuf_Search);

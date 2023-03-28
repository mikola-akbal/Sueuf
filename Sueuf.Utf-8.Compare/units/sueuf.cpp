// This code is submitted to public domain by author - Mikola Akbal̆, 2023

#include <string.h>
#include <wchar.h>

#include "errors.h"
#include "strings.h"
#include "sueuf.h"




#if defined(_M_AMD64)

	/* Realization is in separate assembler module */

#else

extern "C"
uint
Sueuf_Length_In_Bytes(const byte * Sueuf_String)
{
	const byte * Current_Pointer = Sueuf_String;

	byte Current_Byte = *Current_Pointer;




	// If first byte of Sueuf string is 0 - that is null-terminating character

	if (Current_Byte == 0)
	{
		return 0;
	}




	// Move to the second byte

	Current_Pointer++;




	while (true)
	{
		Current_Byte = *Current_Pointer;

		// If current byte is 0 -
		// it can be last zero byte of multibyte symbol sequence
		// or it can be null-terminating character

		if (Current_Byte == 0)
		{
			byte Previous_Byte = *(Current_Pointer - 1);

			// If highest bit of previous byte is 0 -
			// previous byte is last byte of multibyte symbol sequence.
			// That means current zero byte is null-terminating character.

			if ((Previous_Byte & 0x80) == 0)
			{
				break;
			}
		}




		// Move to the next byte

		Current_Pointer++;
	}




	uint Length = (Current_Pointer - Sueuf_String);

	return Length;
}




extern "C"
uint
Sueuf_Length_In_Symbols(const byte * Sueuf_String)
{
	const byte * Current_Pointer = Sueuf_String;

	byte Current_Byte = *Current_Pointer;




	// If first byte of Sueuf string is 0 - that is null-terminating character

	if (Current_Byte == 0)
	{
		return 0;
	}




	// Move to the second byte

	Current_Pointer++;




	while (true)
	{
		Current_Byte = *Current_Pointer;

		// If current byte is 0 -
		// it can be last zero byte of multibyte symbol sequence
		// or it can be null-terminating character

		if (Current_Byte == 0)
		{
			byte Previous_Byte = *(Current_Pointer - 1);

			// If highest bit of previous byte is 0 -
			// previous byte is last byte of multibyte symbol sequence.
			// That means current zero byte is null-terminating character.

			if ((Previous_Byte & 0x80) == 0)
			{
				break;
			}
		}




		// Move to the next byte

		Current_Pointer++;
	}




	uint Length = (Current_Pointer - Sueuf_String);

	return Length;
}




extern "C"
uint
Sueuf_Length_In_Symbols_Prev(const byte * Sueuf_String)
{
	uint Length_In_Bytes = Sueuf_Length_In_Bytes(Sueuf_String);

	uint Non_Last = 0;

	for (uint Index = 0; Index < Length_In_Bytes; Index++)
	{
		if (Sueuf_String[Index] & 0x80)
		{
			Non_Last++;
		}
	}

	return (Length_In_Bytes - Non_Last);
}

#endif




bool
convert_sueuf_to_utf_16_le(const sueuf * input, wchar_t * output, const uint output_buffer_length)
{
	if (output_buffer_length == 0)
	{
		error("convert_sueuf_to_utf_16_le() - output_buffer_length == 0");

		return false;
	}




	bool result = true;




	/// <summary>
	/// input length in bytes
	/// </summary>
	uint input_length = Sueuf_Length_In_Bytes(input);




	/// <summary>
	/// count of symbols already written to output
	/// </summary>
	uint output_length = 0;




	uint index = 0;

	while (index < input_length)
	{
		// Finf first symbol in SUEUF sequence

		uint first = index;

		while (true)
		{
			if (!(*((byte *)input + first) & 0x80))
			{
				break;
			}

			first++;
		}

		uint length = first - index + 1;




		// length of 4 bytes means value of code at least 0x200000 - maximum value that can contain UTF-16 is 0x10FFFF

		if (length >= 4)
		{
			error_uint64("convert_sueuf_to_utf_16_le() - too long SUEUF symbol found. length = ", length);

			// Omit this symbol

			index = first + 1;

			result = false;

			continue;
		}




		uint32 code = 0;

		for (uint i = 0; i < length; i++)
		{
			// Algorithm is very simple

			code <<= 7;

			code |= *((byte *)input + index + i) & 0x7F;
		}




		// Maximum possible value that UTF-16 can contain

		if (code > 0x10FFFF)
		{
			error_hexadecimal("convert_sueuf_to_utf_16_le() - code value is greater than UTF-16 can contain: code = ", code);

			index = first + 1;

			result = false;

			continue;
		}




		// Codes reserved for surrogate symbols - incorrect

		if (code >= 0xD800 && code <= 0xDFFF)
		{
			error_hexadecimal("convert_sueuf_to_utf_16_le() - code value is reserved for UTF-16 surrogate symbols. code = ", code);

			index = first + 1;

			result = false;

			continue;
		}




		// Regular
		if (code <= 0xFFFF)
		{
			length = 1;
		}
		// Surrogate pair
		else
		{
			length = 2;
		}




		if (output_length + length + 1 > output_buffer_length)
		{
			error("convert_sueuf_to_utf_16_le() - there is no more space in output buffer");

			result = false;

			break;
		}




		// Regular
		if (code <= 0xFFFF)
		{
			output[output_length++] = (uint16)code;
		}
		// Surrogate pair
		else
		{
			uint32 code_without_offset = code - 0x10000;

			uint16 high = (uint16)(code_without_offset >> 10 & 0x03FF) + 0xD800;

			uint16 low = (uint16)(code_without_offset & 0x03FF) + 0xDC00;




			output[output_length++] = high;

			output[output_length++] = low;
		}

		index = first + 1;
	}

	output[output_length] = 0;

	return result;
}




bool
convert_utf_16_le_to_sueuf(const wchar_t * input, sueuf * output, const uint output_buffer_length)
{
	if (output_buffer_length == 0)
	{
		error("convert_utf_16_le_to_sueuf() - output_buffer_length == 0");

		return false;
	}




	bool result = true;




	/// <summary>
	/// input length in wchar_t symbols
	/// </summary>
	uint input_length = wcslen(input);




	/// <summary>
	/// count of bytes already written to output
	/// </summary>
	uint output_length = 0;




	for (uint index = 0; index < input_length; index++)
	{
		wchar_t current = input[index];

		uint32 code;

		// Regular
		if (current < 0xD800 || current > 0xDFFF)
		{
			code = current;
		}
		// Surrogate pair
		else
		{
			uint16 high = current;

			if (!(high >= 0xD800 && high <= 0xDBFF))
			{
				error_hexadecimal("convert_utf_16_le_to_sueuf() - wrong high symbol of surrogate pair. high = ", high);

				result = false;

				continue;
			}

			if (index + 1 >= input_length)
			{
				error("convert_utf_16_le_to_sueuf() - last surrogate symbol is corrupted");

				result = false;

				break;
			}




			uint16 low = input[index + 1];

			if (!(low >= 0xDC00 && low <= 0xDFFF))
			{
				error_hexadecimal("convert_utf_16_le_to_sueuf() - wrong low symbol of surrogate pair. low = ", low);

				result = false;

				continue;
			}




			code = (((uint32)high - 0xD800) << 10) + (low - 0xDC00) + 0x10000;

			index++;
		}




		/*	Maximum code value from UTF-16 can be: 0x0010FFFF = 0000.0000.0001.0000.1111.1111.1111.1111
		 *	Only 21 lowest bits are significant - are mapped to 7-7-7 bits of SUEUF
		*/

		byte high_seven   = (byte)(code >> 14 & 0x0000007F);

		byte middle_seven = (byte)(code >>  7 & 0x0000007F);

		byte low_seven    = (byte)(code       & 0x0000007F);




		uint count;

		if (high_seven)
		{
			count = 3;
		}
		else if (middle_seven)
		{
			count = 2;
		}
		else
		{
			count = 1;
		}




		if (output_length + count + 1 > output_buffer_length)
		{
			error("convert_utf_16_le_to_sueuf() - there is no more space in output buffer");

			result = false;

			break;
		}




		if (high_seven)
		{
			*((byte *)output + output_length++) = 0x80 | high_seven;
		}

		if (high_seven || middle_seven)
		{
			*((byte *)output + output_length++) = 0x80 | middle_seven;
		}

		*((byte *)output + output_length++) = low_seven;
	}




	// Place null-termination of SUEUF string
	output[output_length] = 0;




	return result;
}




proc
normalize_char_to_sueuf(char * string)
{
	uint index = 0;

	while (string[index])
	{
		string[index] &= 0x7F;

		// For avoiding string break in case of symbol 0x80 - replace it with space

		if(!string[index]) string[index] = ' ';

		index++;
	}
}




bool
Sueuf_Append(byte * Sueuf_Destination, const uint Destination_Buffer_Length, const byte * Sueuf_Append)
{
	uint destination_length = Sueuf_Length_In_Bytes(destination);

	if (destination_length >= destination_buffer_length)
	{
		error("Sueuf_Append() - invalid parameter: destination_length >= destination_buffer_length");

		return false;
	}




	uint append_length = Sueuf_Length_In_Bytes(append);

	bool result;

	uint copy_length;

	if (destination_length + append_length + 1 <= destination_buffer_length)
	{
		copy_length = append_length;

		result = true;
	}
	else
	{
		error("Sueuf_Append() - destination buffer is too small, append string is truncated");

		copy_length = destination_buffer_length - destination_length - 1;

		result = false;
	}




	memcpy(destination + destination_length, append, copy_length * sizeof(byte));

	destination[destination_length + copy_length] = 0;




	return result;
}




sueuf *
sueuf_search(const sueuf * string, const sueuf * search)
{
	uint string_length = Sueuf_Length_In_Bytes(string);

	uint search_length = Sueuf_Length_In_Bytes(search);




	const byte * current = string;

	while (true)
	{
		byte * result = memory_search(current, string_length - (current - string), search, search_length);

		if (result == null)
		{
			return null;
		}




		// Found on string begin

		if (result == string)
		{
			return (sueuf *)result;
		}




		// If previous byte has 0 in highest bit - found sequence is on the multibyte sequence boundary - we found

		if (!(*(result - 1) & 0x80))
		{
			return (sueuf *)result;
		}




		// Else - continue search

		current = result + 1;

		if ((uint)(current - (byte *)string) >= string_length)
		{
			return null;
		}
	}
}

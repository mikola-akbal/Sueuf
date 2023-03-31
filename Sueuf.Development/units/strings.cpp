#include <string.h>
#include <wchar.h>

#include "errors.h"
#include "strings.h"




bool
convert_char_to_wchar_t(const char * input, wchar_t * output, const uint output_buffer_length)
{
	if(output_buffer_length == 0)
	{
		error("convert_char_to_wchar_t() - output_buffer_length == 0");

		return false;
	}




	bool result = true;

	uint input_length = strlen(input);
	uint conversion_length = input_length;

	if (input_length > output_buffer_length - 1)
	{
		conversion_length = output_buffer_length - 1;
		error("convert_char_to_wchar_t() - input_length > output_buffer_length - 1");
		result = false;
	}

	for (uint i = 0; i < conversion_length; i++)
	{
		char current = input[i];

		if(current & 0x80)
		{
			current &= 0x7F;
			error("convert_char_to_wchar_t() - non US-ASCII symbol found, bit 7 is set to 0");
			/* For avoiding string break in case of symbol 0x80 - replace it with space */
			if(!current){
				current = ' ';
				error("convert_char_to_wchar_t() - symbol 0x80 after setting bit 7 to 0 was replaced by space - for avoiding string break");
			}
			result = false;
		}
		output[i] = current;
	}

	output[conversion_length] = 0;

	return result;
}




bool
convert_wchar_t_to_char(const wchar_t * input, char * output, const uint output_buffer_length)
{
	if(output_buffer_length == 0)
	{
		error("convert_wchar_t_to_char() - output_buffer_length == 0");

		return false;
	}




	bool result = true;

	uint input_length = wcslen(input);
	uint conversion_length = input_length;

	if (input_length > output_buffer_length - 1)
	{
		conversion_length = output_buffer_length - 1;
		error("convert_wchar_t_to_char() - input_length > output_buffer_length - 1");
		result = false;
	}

	for (uint i = 0; i < conversion_length; i++)
	{
		wchar_t current = input[i];

		if(current > (wchar_t)0x7F)
		{
			current &= (wchar_t)0x7F;
			error("convert_wchar_t_to_char() - non US-ASCII symbol found, bit 7 and higher are set to 0");

			/* For avoiding string break in case of symbol with low 7 bits equal to 0 - replace it with space */
			if(!current)
			{
				current = L' ';
				error_hexadecimal("convert_wchar_t_to_char() - symbol with low 7 bits equal to 0 was replaced by space - for avoiding string break. Symbol = ", (uint64)input[i]);
			}

			result = false;
		}
		output[i] = (char)current;
	}

	output[conversion_length] = 0;

	return result;
}




proc
normalize_char_to_utf8(char * string, bool executing_of_error)
{
	uint index = 0;

	while (string[index])
	{
		string[index] &= 0x7F;

		/* For avoiding string break in case of symbol 0x80 - replace it with space */
		if (!string[index]) string[index] = ' ';

		index++;
	}
}




bool
convert_utf_16_le_to_utf8(const wchar_t * input, byte * output, const uint output_buffer_length, bool executing_of_error)
{
	if (output_buffer_length == 0)
	{
		if (executing_of_error == false)
		{
			error("convert_utf_16_le_to_utf8() - output_buffer_length == 0");
		}

		return false;
	}




	bool result = true;

	/* input length in wchar_t symbols */
	uint input_length = wcslen(input);

	/* count of bytes already written to output */
	uint output_length = 0;

	for (uint index = 0; index < input_length; index++)
	{
		wchar_t current = input[index];

		uint32 code;

		/* Regular */
		if (current < 0xD800 || current > 0xDFFF)
		{
			code = current;
		}
		/* Surrogate pair */
		else
		{
			uint16 high = current;

			if (!(high >= 0xD800 && high <= 0xDBFF))
			{
				if (executing_of_error == false)
				{
					error_hexadecimal("convert_utf_16_le_to_utf8() - wrong high symbol of surrogate pair. high = ", high);
				}

				result = false;

				continue;
			}

			if (index + 1 >= input_length)
			{
				if (executing_of_error == false)
				{
					error("convert_utf_16_le_to_utf8() - last surrogate symbol is corrupted");
				}

				result = false;

				break;
			}

			uint16 low = input[index + 1];

			if (!(low >= 0xDC00 && low <= 0xDFFF))
			{
				if (executing_of_error == false)
				{
					error_hexadecimal("convert_utf_16_le_to_utf8() - wrong low symbol of surrogate pair. low = ", low);
				}

				result = false;

				continue;
			}

			code = (((uint32)high - 0xD800) << 10) + (low - 0xDC00) + 0x10000;

			index++;
		}




		/* Maximum code value from UTF-16 can be: 0x0010FFFF = 0000.0000.0001.0000.1111.1111.1111.1111
		 * Только 21 младшие биты - значащие
		*/

		uint count;

		if (code <= 0x0000007F)
		{
			count = 1;
		}
		else if (code <= 0x000007FF)
		{
			count = 2;
		}
		else if (code <= 0x0000FFFF)
		{
			count = 3;
		}
		else
		{
			count = 4;
		}

		if (output_length + count + 1 > output_buffer_length)
		{
			if (executing_of_error == false)
			{
				error("convert_utf_16_le_to_utf8() - there is no more space in output buffer");
			}

			result = false;

			break;
		}

		/*  | Байтов | Значащих бит | Схема                               |
		    ---------------------------------------------------------------
		    |   1    |       7      | 0xxxxxxx                            |
			|   2    |      11      | 110xxxxx 10xxxxxx                   |
		    |   3    |      16      | 1110xxxx 10xxxxxx 10xxxxxx          |
		    |   4    |      21      | 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx |

										byte0    byte1    byte2    byte3

			Начать заполнение с младших битов номера символа,
			поставив их в младшие биты последнего октета,
			продолжить справа налево до первого октета.
			Свободные биты первого октета, оставшиеся незадействованными,
			заполнить нулями.
		*/

		if (count == 1)
		{
			byte byte0 = (byte)code; /* Старший бит УЖЕ нулевой */

			*((byte *)output + output_length++) = byte0;
		}
		else if (count == 2)
		{
			byte byte1 = ((byte)code & 0x3F) | 0x80;
			byte byte0 = ((byte)(code >> 6) & 0x1F) | 0xC0;

			*((byte *)output + output_length++) = byte0;
			*((byte *)output + output_length++) = byte1;
		}
		else if (count == 3)
		{
			byte byte2 = ((byte)code & 0x3F) | 0x80;
			byte byte1 = ((byte)(code >> 6)  & 0x3F) | 0x80;
			byte byte0 = ((byte)(code >> 12) & 0x0F) | 0xE0;

			*((byte *)output + output_length++) = byte0;
			*((byte *)output + output_length++) = byte1;
			*((byte *)output + output_length++) = byte2;
		}
		// count == 4
		else
		{ 
			byte byte3 = ((byte)code & 0x3F) | 0x80;
			byte byte2 = ((byte)(code >> 6)  & 0x3F) | 0x80;
			byte byte1 = ((byte)(code >> 12) & 0x3F) | 0x80;
			byte byte0 = ((byte)(code >> 18) & 0x07) | 0xF0;

			*((byte *)output + output_length++) = byte0;
			*((byte *)output + output_length++) = byte1;
			*((byte *)output + output_length++) = byte2;
			*((byte *)output + output_length++) = byte3;
		}
	}

	/* Place null-termination of UTF-8 string */
	output[output_length] = 0;

	return result;
}




uint
utf8_length_in_bytes(const char * UTF8String)
{
	return strlen(UTF8String);
}




bool
wchar_t_append(wchar_t * destination, const uint destination_buffer_length, const wchar_t * append, bool executing_of_error)
{
	uint destination_length = wcslen(destination);

	if (destination_length >= destination_buffer_length)
	{
		if (executing_of_error == false)
		{
			error("wchar_t_append() - invalid parameter: destination_length >= destination_buffer_length");
		}

		return false;
	}




	uint append_length = wcslen(append);

	bool result;

	uint copy_length;

	if(destination_length + append_length + 1 <= destination_buffer_length)
	{
		copy_length = append_length;

		result = true;
	}
	else
	{
		if (executing_of_error == false)
		{
			error("wchar_t_append() - destination buffer is too small, append string is truncated");
		}

		copy_length = destination_buffer_length - destination_length - 1;

		result = false;
	}

	memcpy(destination + destination_length, append, copy_length * sizeof(wchar_t));

	destination[destination_length + copy_length] = 0;

	return result;
}




bool
char_append(char * destination, const uint destination_buffer_length, const char * append, bool executing_of_error)
{
	uint destination_length = strlen(destination);

	if (destination_length >= destination_buffer_length)
	{
		if (executing_of_error == false)
		{
			error("char_append() - invalid parameter: destination_length >= destination_buffer_length");
		}

		return false;
	}




	uint append_length = strlen(append);

	bool result;

	uint copy_length;

	if (destination_length + append_length + 1 <= destination_buffer_length)
	{
		copy_length = append_length;

		result = true;
	}
	else
	{
		if (executing_of_error == false)
		{
			error("char_append() - destination buffer is too small, append string is truncated");
		}

		copy_length = destination_buffer_length - destination_length - 1;

		result = false;
	}




	memcpy(destination + destination_length, append, copy_length * sizeof(char));

	destination[destination_length + copy_length] = 0;

	return result;
}




#if defined(_M_AMD64)

	/* Realization in separate assembler module */

#else

extern "C"
byte *
memory_search(readonly byte * memory, readonly uint memory_length, readonly byte * readonly search, readonly uint search_length)
{
	if (memory_length < search_length)
	{
		return null;
	}




	const byte * last = memory + memory_length - search_length;

	uint segments = search_length / sizeof(uint);

	uint residue = search_length % sizeof(uint);

	for (; memory <= last; memory++)
	{
		bool nested_continue = false;
		for(uint index = 0; index < segments; index++)
		{
			if(*((uint *)memory + index) != *((uint *)search + index))
			{
				nested_continue = true;
				break;
			}
		}
		if(nested_continue) continue;

		for(uint index = 0; index < residue; index++)
		{
			if(*(memory + segments * sizeof(uint) + index) != *(search + segments * sizeof(uint) + index))
			{
				nested_continue = true;
				break;
			}
		}
		if(nested_continue) continue;

		return (byte *)memory;
	}

	return null;
}




extern "C"
uint16
swap16(const uint16 value)
{
	uint16 result;

	*((uint8 *)&result + 0) = *((uint8 *)&value + 1);
	*((uint8 *)&result + 1) = *((uint8 *)&value + 0);

	return result;
}




extern "C"
uint32
swap32(const uint32 value)
{
	uint32 result;

	*((uint8 *)&result + 0) = *((uint8 *)&value + 3);
	*((uint8 *)&result + 1) = *((uint8 *)&value + 2);
	*((uint8 *)&result + 2) = *((uint8 *)&value + 1);
	*((uint8 *)&result + 3) = *((uint8 *)&value + 0);

	return result;
}




extern "C"
uint64
swap64(const uint64 value)
{
	uint64 result;

	*((uint8 *)&result + 0) = *((uint8 *)&value + 7);
	*((uint8 *)&result + 1) = *((uint8 *)&value + 6);
	*((uint8 *)&result + 2) = *((uint8 *)&value + 5);
	*((uint8 *)&result + 3) = *((uint8 *)&value + 4);
	*((uint8 *)&result + 4) = *((uint8 *)&value + 3);
	*((uint8 *)&result + 5) = *((uint8 *)&value + 2);
	*((uint8 *)&result + 6) = *((uint8 *)&value + 1);
	*((uint8 *)&result + 7) = *((uint8 *)&value + 0);

	return result;
}

#endif

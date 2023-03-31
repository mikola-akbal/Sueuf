// This code is submitted to public domain by author - Mikola Akbal̆, 2023

#include <string.h>
#include <wchar.h>

#include "errors.h"
#include "strings.h"
#include "Sueuf.h"




/// <summary>
/// Sueuf
/// </summary>
namespace Sueuf
{
	/// <summary>
	/// Byte of Sueuf
	/// </summary>
	namespace Byte
	{
		/// <summary>
		/// Bits of payload in Sueuf byte
		/// </summary>
		static readonly uint8 Bits_Of_Payload = 7;




		/// <summary>
		/// Sueuf byte payload mask - low 7 bits of byte is payload
		/// </summary>
		static readonly uint8 Payload_Mask = 0x7F;




		/// <summary>
		/// Mask of the highest bit of Sueuf byte
		/// </summary>
		static readonly uint8 Highest_Bit_Mask = 0x80;




		/// <summary>
		/// Byte with highest bit set to one.
		/// Low 7 bits are set to zeros.
		/// </summary>
		static readonly uint8 Highest_Bit_One = 0x80;




		/// <summary>
		/// Returns  true, if highest bit of Sueuf byte is zero.
		/// Returns false, if highest bit of Sueuf byte is one.
		/// </summary>
		inlay bool Highest_Bit_Is_Zero(readonly byte Byte)
		{
			return ((Byte & Highest_Bit_Mask) == 0);
		}




		/// <summary>
		/// Returns  true, if highest bit of Sueuf byte is one.
		/// Returns false, if highest bit of Sueuf byte is zero.
		/// </summary>
		inlay bool Highest_Bit_Is_One(readonly byte Byte)
		{
			return ((Byte & Highest_Bit_Mask) != 0);
		}
	}
}




/// <summary>
/// UTF-16
/// </summary>
namespace Utf_16
{
	/// <summary>
	/// Maximal code value that UTF-16 can represent
	/// </summary>
	static readonly uint32 Maximal_Code_Value = 0x10FFFF;




	/// <summary>
	/// UTF-16 surrogate pair
	/// </summary>
	namespace Surrogate_Pair
	{
		/// <summary>
		/// UTF-16 surrogate pair diapason begin
		/// </summary>
		static readonly uint16 Diapason_Begin = 0xD800;




		/// <summary>
		/// UTF-16 surrogate pair diapason end
		/// </summary>
		static readonly uint16 Diapason_End = 0xDFFF;




		/// <summary>
		/// Offset that is used in code representation in surrogate pair
		/// </summary>
		/// 
		/// <remarks>
		/// Surrogate pair contains code that is offset from this value.
		/// Codes lower this value are represented by single UTF-16 symbol.
		/// There is no sense to keep this offset in surrogate pair - it takes bit place.
		/// </remarks>
		static readonly uint32 Code_Offset = 0x10000;




		/// <summary>
		/// UTF-16 surrogate pair symbol
		/// </summary>
		namespace Symbol
		{
			/// <summary>
			/// Bits of payload in UTF-16 surrogate pair symbol
			/// </summary>
			static readonly uint8 Bits_Of_Payload = 10;




			/// <summary>
			/// Payload mask of UTF-16 surrogate pair symbol - low 10 bits of UTF-16 symbol is payload
			/// </summary>
			static readonly uint16 Payload_Mask = 0x03FF;




			/// <summary>
			/// UTF-16 surrogate pair high symbol
			/// </summary>
			namespace High
			{
				/// <summary>
				/// UTF-16 surrogate pair high symbol diapason begin
				/// </summary>
				static readonly uint16 Diapason_Begin = 0xD800;




				/// <summary>
				/// UTF-16 surrogate pair high symbol diapason end
				/// </summary>
				static readonly uint16 Diapason_End = 0xDBFF;
			}




			/// <summary>
			/// UTF-16 surrogate pair low symbol
			/// </summary>
			namespace Low
			{
				/// <summary>
				/// UTF-16 surrogate pair low symbol diapason begin
				/// </summary>
				static readonly uint16 Diapason_Begin = 0xDC00;




				/// <summary>
				/// UTF-16 surrogate pair low symbol diapason end
				/// </summary>
				static readonly uint16 Diapason_End = 0xDFFF;
			}
		}
	}
}




/// <summary>
/// UTF-8
/// </summary>
namespace Utf_8
{

}




#if defined(_M_AMD64)

	/* Realization is in separate assembler module */

#else

extern "C"
uint
Sueuf_Length_In_Bytes(readonly byte * readonly Sueuf_String)
{
	readonly byte * Current_Pointer = Sueuf_String;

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

			if (Sueuf::Byte::Highest_Bit_Is_Zero(Previous_Byte))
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




/// <remarks>
/// This algorithm looks strange.
/// It is C-version of the most efficient algorithm of this function in amd64 module.
/// </remarks>
extern "C"
uint
Sueuf_Length_In_Symbols(readonly byte * readonly Sueuf_String)
{
	readonly uint Length_In_Bytes = Sueuf_Length_In_Bytes(Sueuf_String);




	/// <summary>
	/// Counter of bytes that are not last in symbol multibyte sequence
	/// </summary>
	uint Non_Last_Byte_Counter = 0;




	for (uint Index = 0; Index < Length_In_Bytes; Index++)
	{
		if (Sueuf::Byte::Highest_Bit_Is_One(Sueuf_String[Index]))
		{
			Non_Last_Byte_Counter++;
		}
	}




	return (Length_In_Bytes - Non_Last_Byte_Counter);
}

#endif




bool
Convert_Sueuf_To_Utf_16_Le(readonly byte * readonly Input_Sueuf_String, wchar_t * readonly Output_Wchar_T_Buffer, readonly uint Output_Buffer_Length)
{
	if (Output_Buffer_Length == 0)
	{
		error("Convert_Sueuf_To_Utf_16_Le() - Output_Buffer_Length == 0");

		return false;
	}




	bool Result = true;




	/// <summary>
	/// Input Sueuf string length in bytes
	/// </summary>
	readonly uint Input_Sueuf_String_Length_In_Bytes = Sueuf_Length_In_Bytes(Input_Sueuf_String);




	/// <summary>
	/// Count of wchar_t symbols already written to Output_Wchar_T_Buffer
	/// </summary>
	uint Output_Length = 0;




	/// <summary>
	/// Byte index in Input_Sueuf_String
	/// </summary>
	uint Input_Byte_Index = 0;




	while (Input_Byte_Index < Input_Sueuf_String_Length_In_Bytes)
	{
		/// <summary>
		/// Index of last byte of current Sueuf symbol multibyte sequence
		/// </summary>
		uint Last_Byte_Index = Input_Byte_Index;




		// Find last byte of current Sueuf symbol multibyte sequence

		while (true)
		{
			if (Sueuf::Byte::Highest_Bit_Is_Zero(*(Input_Sueuf_String + Last_Byte_Index)))
			{
				break;
			}

			Last_Byte_Index++;
		}




		/// <summary>
		/// Sueuf symbol multibyte sequence length
		/// </summary>
		readonly uint Symbol_Sequence_Length = Last_Byte_Index - Input_Byte_Index + 1;




		// Length of 4 bytes means value of code at least 0x200000.
		// Maximal value that can contain UTF-16 is 0x10FFFF (Utf_16::Maximal_Code_Value).

		if (Symbol_Sequence_Length >= 4)
		{
			error_uint64("Convert_Sueuf_To_Utf_16_Le() - too long Sueuf symbol found. Symbol_Sequence_Length = ", Symbol_Sequence_Length);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		/// <summary>
		/// Unicode code of symbol.
		/// uint32 for UTF-16 is enough.
		/// </summary>
		uint32 Code = 0;

		for (uint Index = 0; Index < Symbol_Sequence_Length; Index++)
		{
			// Algorithm is very simple

			Code <<= Sueuf::Byte::Bits_Of_Payload;

			Code |= *(Input_Sueuf_String + Input_Byte_Index + Index) & Sueuf::Byte::Payload_Mask;
		}




		// Maximal possible value that UTF-16 can contain is 0x10FFFF (Utf_16::Maximal_Code_Value)

		if (Code > Utf_16::Maximal_Code_Value)
		{
			error_hexadecimal("Convert_Sueuf_To_Utf_16_Le() - Code value is greater than UTF-16 can contain: Code = ", Code);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		// Codes reserved for surrogate symbols.
		// Symbol with this code is incorrect - surrogate symbols are used in UTF-16 only.

		if (Code >= Utf_16::Surrogate_Pair::Diapason_Begin &&
			Code <= Utf_16::Surrogate_Pair::Diapason_End)
		{
			error_hexadecimal("Convert_Sueuf_To_Utf_16_Le() - Code value is reserved for UTF-16 surrogate symbols. Code = ", Code);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		/// <summary>
		/// Count of UTF-16 symbols that are need for representing this Code value
		/// </summary>
		uint Utf_16_Symbols_Count;




		// Regular - code is represented by single UTF-16 symbol
		if (Code <= 0xFFFF)
		{
			Utf_16_Symbols_Count = 1;
		}
		// Code is represented by surrogate pair
		else
		{
			Utf_16_Symbols_Count = 2;
		}




		if (Output_Length + Utf_16_Symbols_Count + 1 > Output_Buffer_Length)
		{
			error("Convert_Sueuf_To_Utf_16_Le() - there is no more space in output buffer");

			// Finish processing

			Result = false;

			break;
		}




		// Regular - code is represented by single UTF-16 symbol
		if (Code <= 0xFFFF)
		{
			Output_Wchar_T_Buffer[Output_Length] = (uint16)Code;

			Output_Length++;
		}
		// Code is represented by surrogate pair
		else
		{
			uint32 Code_Without_Offset = Code - Utf_16::Surrogate_Pair::Code_Offset;

			uint16 High = (uint16)(Code_Without_Offset >> Utf_16::Surrogate_Pair::Symbol::Bits_Of_Payload & Utf_16::Surrogate_Pair::Symbol::Payload_Mask) + Utf_16::Surrogate_Pair::Symbol::High::Diapason_Begin;

			uint16 Low  = (uint16)(Code_Without_Offset													  & Utf_16::Surrogate_Pair::Symbol::Payload_Mask) + Utf_16::Surrogate_Pair::Symbol::Low ::Diapason_Begin;




			Output_Wchar_T_Buffer[Output_Length] = High;

			Output_Length++;




			Output_Wchar_T_Buffer[Output_Length] = Low;

			Output_Length++;
		}




		// Move to the next Sueuf symbol

		Input_Byte_Index = Last_Byte_Index + 1;
	}




	// Place null-termination of wchar_t string

	Output_Wchar_T_Buffer[Output_Length] = 0;




	return Result;
}




bool
Convert_Utf_16_Le_To_Sueuf(readonly wchar_t * readonly Input_Wchar_T_String, byte * readonly Sueuf_Output_Buffer, readonly uint Output_Buffer_Length)
{
	if (Output_Buffer_Length == 0)
	{
		error("Convert_Utf_16_Le_To_Sueuf() - Output_Buffer_Length == 0");

		return false;
	}




	bool Result = true;




	/// <summary>
	/// Input string length in wchar_t symbols
	/// </summary>
	readonly uint Input_String_Length_In_Wchar_T_Symbols = wcslen(Input_Wchar_T_String);




	/// <summary>
	/// Count of bytes already written to Sueuf_Output_Buffer
	/// </summary>
	uint Output_Length = 0;




	for (uint Wchar_T_Symbol_Index = 0; Wchar_T_Symbol_Index < Input_String_Length_In_Wchar_T_Symbols; Wchar_T_Symbol_Index++)
	{
		readonly wchar_t Current_Wchar_T_Symbol = Input_Wchar_T_String[Wchar_T_Symbol_Index];




		/// <summary>
		/// Unicode code of symbol.
		/// uint32 for UTF-16 is enough.
		/// </summary>
		uint32 Code;

		// Regular - code is represented by single UTF-16 symbol
		if (Current_Wchar_T_Symbol < Utf_16::Surrogate_Pair::Diapason_Begin ||
			Current_Wchar_T_Symbol > Utf_16::Surrogate_Pair::Diapason_End)
		{
			Code = Current_Wchar_T_Symbol;
		}
		// Code is represented by surrogate pair
		else
		{
			// High symbol comes first

			readonly uint16 High_Symbol = Current_Wchar_T_Symbol;

			if (!(High_Symbol >= Utf_16::Surrogate_Pair::Symbol::High::Diapason_Begin &&
				  High_Symbol <= Utf_16::Surrogate_Pair::Symbol::High::Diapason_End))
			{
				error_hexadecimal("Convert_Utf_16_Le_To_Sueuf() - wrong high symbol of surrogate pair. High_Symbol = ", High_Symbol);

				// Omit this symbol

				Result = false;

				continue;
			}




			if (Wchar_T_Symbol_Index + 1 >= Input_String_Length_In_Wchar_T_Symbols)
			{
				error("Convert_Utf_16_Le_To_Sueuf() - last surrogate symbol is corrupted");

				// Finish processing

				Result = false;

				break;
			}




			readonly uint16 Low_Symbol = Input_Wchar_T_String[Wchar_T_Symbol_Index + 1];

			if (!(Low_Symbol >= Utf_16::Surrogate_Pair::Symbol::Low::Diapason_Begin &&
				  Low_Symbol <= Utf_16::Surrogate_Pair::Symbol::Low::Diapason_End))
			{
				error_hexadecimal("Convert_Utf_16_Le_To_Sueuf() - wrong Low symbol of surrogate pair. Low_Symbol = ", Low_Symbol);

				// Omit this symbol

				Result = false;

				continue;
			}




			Code = (((uint32)High_Symbol - Utf_16::Surrogate_Pair::Symbol::High::Diapason_Begin) << Utf_16::Surrogate_Pair::Symbol::Bits_Of_Payload) + (Low_Symbol - Utf_16::Surrogate_Pair::Symbol::Low::Diapason_Begin) + Utf_16::Surrogate_Pair::Code_Offset;




			// Move index additionally forward because of surrogate pair

			Wchar_T_Symbol_Index++;
		}




		// Maximal code value from UTF-16 can be: 0x0010FFFF = 0000.0000.0001.0000.1111.1111.1111.1111
		// Only 21 lowest bits are significant - they are mapped to 7-7-7 bits of Sueuf

		byte   High_Seven = (byte)(Code >> (2 * Sueuf::Byte::Bits_Of_Payload)) & Sueuf::Byte::Payload_Mask;

		byte Middle_Seven = (byte)(Code >>		Sueuf::Byte::Bits_Of_Payload ) & Sueuf::Byte::Payload_Mask;

		byte	Low_Seven = (byte) Code										   & Sueuf::Byte::Payload_Mask;




		uint Count_Of_Sueuf_Bytes;

		if (High_Seven != 0)
		{
			Count_Of_Sueuf_Bytes = 3;
		}
		else if (Middle_Seven != 0)
		{
			Count_Of_Sueuf_Bytes = 2;
		}
		else
		{
			Count_Of_Sueuf_Bytes = 1;
		}




		if (Output_Length + Count_Of_Sueuf_Bytes + 1 > Output_Buffer_Length)
		{
			error("Convert_Utf_16_Le_To_Sueuf() - there is no more space in output buffer");

			// Finish processing

			Result = false;

			break;
		}




		if (High_Seven != 0)
		{
			*(Sueuf_Output_Buffer + Output_Length) = Sueuf::Byte::Highest_Bit_One | High_Seven;

			Output_Length++;
		}




		if ((  High_Seven != 0) ||
			(Middle_Seven != 0))
		{
			*(Sueuf_Output_Buffer + Output_Length) = Sueuf::Byte::Highest_Bit_One | Middle_Seven;

			Output_Length++;
		}




		*(Sueuf_Output_Buffer + Output_Length) = Low_Seven;

		Output_Length++;
	}




	// Place null-termination of Sueuf string

	Sueuf_Output_Buffer[Output_Length] = 0;




	return Result;
}




bool
Convert_Sueuf_To_Utf_8(readonly byte * readonly Input_Sueuf_String, byte * readonly Output_Utf_8_Buffer, readonly uint Output_Buffer_Length)
{
	if (Output_Buffer_Length == 0)
	{
		error("Convert_Sueuf_To_Utf_8() - Output_Buffer_Length == 0");

		return false;
	}




	bool Result = true;




	/// <summary>
	/// Input Sueuf string length in bytes
	/// </summary>
	readonly uint Input_Sueuf_String_Length_In_Bytes = Sueuf_Length_In_Bytes(Input_Sueuf_String);




	/// <summary>
	/// Count of bytes already written to Output_Utf_8_Buffer
	/// </summary>
	uint Output_Length = 0;




	/// <summary>
	/// Byte index in Input_Sueuf_String
	/// </summary>
	uint Input_Byte_Index = 0;




	while (Input_Byte_Index < Input_Sueuf_String_Length_In_Bytes)
	{
		/// <summary>
		/// Index of last byte of current Sueuf symbol multibyte sequence
		/// </summary>
		uint Last_Byte_Index = Input_Byte_Index;




		// Find last byte of current Sueuf symbol multibyte sequence

		while (true)
		{
			if (Sueuf::Byte::Highest_Bit_Is_Zero(*(Input_Sueuf_String + Last_Byte_Index)))
			{
				break;
			}

			Last_Byte_Index++;
		}




		/// <summary>
		/// Sueuf symbol multibyte sequence length
		/// </summary>
		readonly uint Symbol_Sequence_Length = Last_Byte_Index - Input_Byte_Index + 1;




		// Length of 4 bytes means value of code at least 0x200000.
		// Maximal value that can contain UTF-16 is 0x10FFFF (Utf_16::Maximal_Code_Value).

		if (Symbol_Sequence_Length >= 4)
		{
			error_uint64("Convert_Sueuf_To_Utf_8() - too long Sueuf symbol found. Symbol_Sequence_Length = ", Symbol_Sequence_Length);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		uint32 Code = 0;

		for (uint Index = 0; Index < Symbol_Sequence_Length; Index++)
		{
			// Algorithm is very simple

			Code <<= Sueuf::Byte::Bits_Of_Payload;

			Code |= *(Input_Sueuf_String + Input_Byte_Index + Index) & Sueuf::Byte::Payload_Mask;
		}




		// Maximal possible value that UTF-16 can contain is 0x10FFFF (Utf_16::Maximal_Code_Value)

		if (Code > Utf_16::Maximal_Code_Value)
		{
			error_hexadecimal("Convert_Sueuf_To_Utf_8() - Code value is greater than UTF-16 can contain: Code = ", Code);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		// Codes reserved for surrogate symbols.
		// Symbol with this code is incorrect - surrogate symbols are used in UTF-16 only.

		if (Code >= Utf_16::Surrogate_Pair::Diapason_Begin &&
			Code <= Utf_16::Surrogate_Pair::Diapason_End)
		{
			error_hexadecimal("Convert_Sueuf_To_Utf_8() - Code value is reserved for UTF-16 surrogate symbols. Code = ", Code);

			// Omit this symbol

			Input_Byte_Index = Last_Byte_Index + 1;

			Result = false;

			continue;
		}




		/// <summary>
		/// Count of UTF-16 symbols that are need for representing this Code value
		/// </summary>
		uint Utf_16_Symbols_Count;




		// Regular - code is represented by single UTF-16 symbol
		if (Code <= 0xFFFF)
		{
			Utf_16_Symbols_Count = 1;
		}
		// Code is represented by surrogate pair
		else
		{
			Utf_16_Symbols_Count = 2;
		}




		if (Output_Length + Utf_16_Symbols_Count + 1 > Output_Buffer_Length)
		{
			error("Convert_Sueuf_To_Utf_8() - there is no more space in output buffer");

			// Finish processing

			Result = false;

			break;
		}




		// Regular - code is represented by single UTF-16 symbol
		if (Code <= 0xFFFF)
		{
			Output_Utf_8_Buffer[Output_Length] = (uint16)Code;

			Output_Length++;
		}
		// Code is represented by surrogate pair
		else
		{
			uint32 Code_Without_Offset = Code - Utf_16::Surrogate_Pair::Code_Offset;

			uint16 High = (uint16)(Code_Without_Offset >> Utf_16::Surrogate_Pair::Symbol::Bits_Of_Payload & Utf_16::Surrogate_Pair::Symbol::Payload_Mask) + Utf_16::Surrogate_Pair::Symbol::High::Diapason_Begin;

			uint16 Low  = (uint16)(Code_Without_Offset													  & Utf_16::Surrogate_Pair::Symbol::Payload_Mask) + Utf_16::Surrogate_Pair::Symbol::Low ::Diapason_Begin;




			Output_Utf_8_Buffer[Output_Length] = High;

			Output_Length++;




			Output_Utf_8_Buffer[Output_Length] = Low;

			Output_Length++;
		}




		// Move to the next Sueuf symbol

		Input_Byte_Index = Last_Byte_Index + 1;
	}




	// Place null-termination of wchar_t string

	Output_Utf_8_Buffer[Output_Length] = 0;




	return Result;
}




proc
Normalize_Char_To_Sueuf(char * readonly String)
{
	uint Index = 0;

	while (String[Index] != 0)
	{
		String[Index] &= Sueuf::Byte::Payload_Mask;




		// For avoiding string break in case of symbol 0x80 - replace it with space

		if (String[Index] == 0)
		{
			String[Index] = ' ';
		}




		Index++;
	}
}




bool
Sueuf_Append(byte * readonly Destination, readonly uint Destination_Buffer_Length, readonly byte * readonly Append)
{
	readonly uint Destination_Length_In_Bytes = Sueuf_Length_In_Bytes(Destination);

	if (Destination_Length_In_Bytes >= Destination_Buffer_Length)
	{
		error("Sueuf_Append() - invalid parameter: Destination_Length_In_Bytes >= Destination_Buffer_Length");

		return false;
	}




	readonly uint Append_Length_In_Bytes = Sueuf_Length_In_Bytes(Append);




	bool Result;




	uint Copy_Length_In_Bytes;

	if (Destination_Length_In_Bytes + Append_Length_In_Bytes + 1 <= Destination_Buffer_Length)
	{
		Copy_Length_In_Bytes = Append_Length_In_Bytes;

		Result = true;
	}
	else
	{
		error("Sueuf_Append() - destination buffer is too small, append string is truncated");

		Copy_Length_In_Bytes = Destination_Buffer_Length - Destination_Length_In_Bytes - 1;

		Result = false;
	}




	memcpy(Destination + Destination_Length_In_Bytes, Append, Copy_Length_In_Bytes);

	Destination[Destination_Length_In_Bytes + Copy_Length_In_Bytes] = 0;




	return Result;
}




byte *
Sueuf_Search(readonly byte * readonly String, readonly byte * readonly Search)
{
	readonly uint String_Length_In_Bytes = Sueuf_Length_In_Bytes(String);

	readonly uint Search_Length_In_Bytes = Sueuf_Length_In_Bytes(Search);




	readonly byte * Current_Pointer = String;

	while (true)
	{
		uint String_Residue_Length_In_Bytes = String_Length_In_Bytes - (Current_Pointer - String);




		byte * Found_Pointer = memory_search
		(
			Current_Pointer,					// readonly byte * memory
			String_Residue_Length_In_Bytes,		// readonly uint memory_length
			Search,								// readonly byte * readonly search
			Search_Length_In_Bytes				// readonly uint search_length
		);

		if (Found_Pointer == null)
		{
			return null;
		}




		// Found on string begin

		if (Found_Pointer == String)
		{
			return Found_Pointer;
		}




		// If previous byte has 0 in highest bit - found sequence is on the Sueuf multibyte sequence boundary - we found.
		// 
		// Referencing of previous byte is correct - case of (Found_Pointer == String) is catched above.

		if (Sueuf::Byte::Highest_Bit_Is_Zero(*(Found_Pointer - 1)))
		{
			return Found_Pointer;
		}




		// Else - continue search

		Current_Pointer = Found_Pointer + 1;

		if ((uint)(Current_Pointer - String) >= String_Length_In_Bytes)
		{
			return null;
		}
	}
}

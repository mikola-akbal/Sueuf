#include <iostream>

#include "..\units\generic.h"
#include "..\units\Random_Buffer.h"
#include "..\units\memory.h"




#if defined(_M_AMD64)

	extern "C" uint Sueuf_Length_In_Symbols_amd64(const byte * Sueuf_String);

#endif




/// <summary>
/// true  - if highest bit of the Byte is zero.
/// false - if highest bit of the Byte is one.
/// </summary>
#define Highest_Bit_Of_The_Byte_Is_Zero(Byte) (((Byte) & 0x80) == 0)




/// <summary>
/// true  - if highest bit of the Byte is one.
/// false - if highest bit of the Byte is zero.
/// </summary>
#define Highest_Bit_Of_The_Byte_Is_One(Byte) (((Byte) & 0x80) != 0)




static
uint
Sueuf_Length_In_Bytes_C(const byte * Sueuf_String)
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

			if (Highest_Bit_Of_The_Byte_Is_Zero(Previous_Byte))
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




static
uint
Sueuf_Length_In_Symbols_C(const byte * Sueuf_String)
{
	uint Length_In_Bytes = Sueuf_Length_In_Bytes_C(Sueuf_String);




	/// <summary>
	/// Counter of bytes that are not last in symbol multibyte sequence
	/// </summary>
	uint Non_Last_Byte_Counter = 0;




	for (uint Index = 0; Index < Length_In_Bytes; Index++)
	{
		if (Highest_Bit_Of_The_Byte_Is_One(Sueuf_String[Index]))
		{
			Non_Last_Byte_Counter++;
		}
	}




	return (Length_In_Bytes - Non_Last_Byte_Counter);
}




proc
Sueuf_Length_In_Symbols_Realization_Equality()
{
	#if defined(_M_AMD64)

		std::cout << "Sueuf_Length_In_Symbols() - Realization equality\n\n";




		const uint Number_Of_Iterations = 20000;

		std::cout << "Number_Of_Iterations = " << Number_Of_Iterations << "\n";




		const uint Buffer_Length = 2000;

		std::cout << "Buffer_Length = " << Buffer_Length << " bytes\n";




		for (uint Index = 0; Index < Number_Of_Iterations; Index++)
		{
			byte * Buffer = Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values(Buffer_Length);

			if (Buffer == null)
			{
				std::cout << "Exception: Buffer == null\n";

				return;
			}




			// Ensure null-termination

			Buffer[Buffer_Length - 1] = 0;

			Buffer[Buffer_Length - 2] = 0;




			uint Length_In_Symbols_C = Sueuf_Length_In_Symbols_C(Buffer);

			uint Length_In_Symbols_amd64 = Sueuf_Length_In_Symbols_amd64(Buffer);

			if (Length_In_Symbols_C != Length_In_Symbols_amd64)
			{
				std::cout << "Exception: Length_In_Symbols_C != Length_In_Symbols_amd64\n";

				return;
			}




			memory_free(Buffer);
		}




		std::cout << "Done!\n";

	#else

		std::cout << "Sueuf_Length_In_Symbols() - Realization equality is defined only for amd64\n\n";

	#endif
}

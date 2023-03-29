#include <iostream>

#include "..\units\generic.h"




/// <summary>
/// Allocates Buffer of certain length and fills it with random values.
/// 
/// Random values are not cryptographically strong.
/// This Buffer is for testing.
/// 
/// You must free the Buffer after using.
/// </summary>
/// 
/// <param name="Length">Length of Buffer in bytes</param>
/// 
/// <returns>Pointer on the Buffer or null in case of error</returns>
byte * Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values(const uint32 Buffer_Length);




/// <summary>
/// Allocates Buffer of random length and fills it with random values.
/// 
/// Random values are not cryptographically strong.
/// This Buffer is for testing.
/// 
/// You must free the Buffer after using.
/// </summary>
/// 
/// <param name="Minimal_Length">Minimal length of Buffer in bytes</param>
/// <param name="Maximal_Length">Maximal length of Buffer in bytes</param>
/// 
/// <returns>Pointer on the Buffer or null in case of error</returns>
byte * Allocate_Buffer_Of_Random_Length_And_Fill_It_With_Random_Values(const uint32 Minimal_Length, const uint32 Maximal_Length);

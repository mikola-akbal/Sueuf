; This code is submitted to public domain by author - Mikola Akbal, 2023

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" uint Sueuf_Length_In_Symbols(const byte * Sueuf_String);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC Sueuf_Length_In_Symbols
	Sueuf_Length_In_Symbols PROC

				; r11 - assign for keeping non-volatile rdi
				Rdi_Keeper TEXTEQU <r11>

		; save non-volatile registers
		; rdi is used by instruction scasb
		mov Rdi_Keeper, rdi




				; rdi - assign for Current_Pointer
				; rdi - because it is used by instruction scasb
				Current_Pointer TEXTEQU <rdi>

		; Current_Pointer = Sueuf_String (argument)
		mov Current_Pointer, rcx




		; al (Current_Byte) = *Current_Pointer
		mov al, byte ptr [Current_Pointer]

		; if (Current_Byte == 0) goto Zero_Length
		test al, al
		jz Zero_Length




				; r8 - assign for Length_In_Symbols
				Length_In_Symbols TEXTEQU <r8>

		; Length_In_Symbols = 0
		xor Length_In_Symbols, Length_In_Symbols




		; If highest bit of the Current_Byte is one -
		; it is not last byte in multibyte symbol sequence
		test al, 80h
		jnz Second_Byte

			; else - highest bit of the Current_Byte is zero
			; That means it is last byte in multibyte symbol sequence
			; 
			; Length_In_Symbols++
			inc Length_In_Symbols




	Second_Byte:

		; Move to the second byte
		inc Current_Pointer




		; rcx (repeat counter) = maximal value
		mov rcx, not 0

		; al (scanning value) = 0
		xor al, al




	;*********************** while (true) ******************************

	Cycle:

		; Scan forward for zero byte.
		; 
		; scasb subtracts: register "al" - byte in memory (byte ptr [rdi])
		; and sets flags according to result.
		; 
		; repnz repeats scasb while Zero Flag == 0.
		; repnz stops when Zero Flag == 1. In this case that means zero byte is found.
		; 
		; rdi (Current_Pointer) is incremented after execution of instruction scasb automatically.
		repnz scasb

		; If highest bit of previous byte is 0 -
		; previous byte is last byte of multibyte symbol sequence.
		; That means current zero byte is null-terminating character.
		; 
		; rdi (Current_Pointer) points on the byte following the found zero byte.
		test byte ptr [Current_Pointer - 2], 80h
		jz End_Of_Sueuf_String

		jmp Cycle

	;******************** while (true) - end ***************************




				; rax contains return value
				Return_Value TEXTEQU <rax>




	Zero_Length:

		; Result = 0
		xor Return_Value, Return_Value

		jmp Exit




	End_Of_Sueuf_String:

		; Result = Current_Pointer - Sueuf_String - 1;
		; 
		; 1 - movement after last executing of scasb

		mov Return_Value, Current_Pointer

		sub Return_Value, Sueuf_String

		dec Return_Value




	Exit:

		; Restore non-volatile registers
		mov rdi, Rdi_Keeper

		ret

	Sueuf_Length_In_Symbols ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







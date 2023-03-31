; This code is submitted to public domain by author - Mikola Akbal, 2023

; extern "C" uint Sueuf_Length_In_Bytes(readonly byte * Sueuf_String);
EXTERN Sueuf_Length_In_Bytes: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" uint Sueuf_Length_In_Symbols(readonly byte * readonly Sueuf_String);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC Sueuf_Length_In_Symbols
	Sueuf_Length_In_Symbols PROC

		; Save non-volatile registers
		push r12




				; r12 - assign for "Sueuf_String"
				Sueuf_String TEXTEQU <r12>

		; Sueuf_String = argument
		mov Sueuf_String, rcx




				; rax - assign for "Length_In_Bytes"
				Length_In_Bytes TEXTEQU <rax>

		; uint Length_In_Bytes = Sueuf_Length_In_Bytes(Sueuf_String);
		call Sueuf_Length_In_Bytes




		; if (Length_In_Bytes == 0) goto Exit, Result = 0 (already in rax)
		test Length_In_Bytes, Length_In_Bytes
		jz Exit




	;*********************** Cycle ****************************

					; rcx - assign for index in loop
					; rcx is decremented by loop automatically
					Index TEXTEQU <rcx>

			; Index = Length_In_Bytes
			mov Index, Length_In_Bytes




			; Index will go through values { Length_In_Bytes ... 1 }




					; rdx - assign for "Non_Last_Byte_Counter"
					Non_Last_Byte_Counter TEXTEQU <rdx>

			; Non_Last_Byte_Counter = 0
			xor Non_Last_Byte_Counter, Non_Last_Byte_Counter




	; It seems, these 3 instructions is the fastest way of counting highest bit state.
	; 
	; Sequence "test byte ptr []; loopnz; inc Counter; loop Cycle;" is alternative.
	; But for wide used ASCII it gives 4 instructions per byte.
	; Cyrillic letters will give average the same 3 instructions per byte.
	; Letters longer then 2 bytes are rare.
	Cycle:

			; Carry_Flag (CF) = value of [bit 7]
			; Attention - instruction "bt" works only with { word, dword, qword }
			; Memory border is OK - word does not pass it because of null-terminating character
			bt word ptr [Sueuf_String + Index - 1], 7

			; Non_Last_Byte_Counter += Carry_Flag
			adc Non_Last_Byte_Counter, 0

			loop Cycle

	;******************** Cycle - end *************************




		; Result (Length_In_Bytes in rax) = Length_In_Bytes - Non_Last_Byte_Counter
		sub Length_In_Bytes, Non_Last_Byte_Counter




	Exit:

		; Restore non-volatile registers
		pop r12

		ret

	Sueuf_Length_In_Symbols ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







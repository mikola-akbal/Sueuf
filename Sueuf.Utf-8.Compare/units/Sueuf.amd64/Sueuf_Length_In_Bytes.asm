; This code is submitted to public domain by author - Mikola Akbal, 2023

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" uint Sueuf_Length_In_Bytes(const byte * Sueuf_String);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC Sueuf_Length_In_Bytes
	Sueuf_Length_In_Bytes PROC

		; save non-volatile registers
		push rdi

				; r8 - assign for string
				string TEXTEQU <r8>

		; string = argument
		mov string, rcx

		; if(!*(const byte *)string) return 0;
		mov al, byte ptr [string]
		test al, al
		jz zero

		; rcx (rep counter) = maximal value
		mov rcx, not 0

		; al (scanning value) = 0
		xor al, al

				; rdi - assign for current
				current TEXTEQU <rdi>

		; current = string
		mov current, string

	;*********************** while(true) ******************************

	cycle:

		; scan for next zero byte
		repnz scasb

		; if previous byte has 0 in highest bit - it's end of string
		test byte ptr [rdi - 2], 80h
		jz end_of_string
		jmp cycle

	;******************** while(true) - end ***************************

	zero:

		; result = 0
		xor rax, rax
		jmp exit

	end_of_string:

		; result = current - string - 1;
		mov rax, current
		sub rax, string
		dec rax

	exit:

		; restore non-volatile registers
		pop rdi

		ret

	Sueuf_Length_In_Bytes ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







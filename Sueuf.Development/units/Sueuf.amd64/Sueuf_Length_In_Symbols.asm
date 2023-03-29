; This code is submitted to public domain by author - Mikola Akbal, 2023

; extern "C" uint sueuf_length_in_bytes(const sueuf * string);
EXTERN sueuf_length_in_bytes: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" uint sueuf_length_in_symbols(const sueuf * string);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sueuf_length_in_symbols
	sueuf_length_in_symbols PROC

		; save non-volatile registers
		push r12

				; r12 - assign for "string"
				string TEXTEQU <r12>

		; string = argument
		mov string, rcx

				; rax - assign for "length_in_bytes"
				length_in_bytes TEXTEQU <rax>

		; uint length_in_bytes = sueuf_length_in_bytes(string);
		call sueuf_length_in_bytes

		; if(length_in_bytes == 0) goto exit, result = 0 (already in rax)
		test length_in_bytes, length_in_bytes
		jz exit

	;*********************** cycle ****************************

					; rcx - assign for "index" in loop
					index TEXTEQU <rcx>

			; index = length_in_bytes
			mov index, length_in_bytes

			; index = length_in_bytes...1

					; rdx - assign for "non_last"
					non_last TEXTEQU <rdx>

			; non_last = 0
			xor non_last, non_last

	cycle:

			; carry_flag = value of [bit 7]
			; attention - instruction "bt" works only with { word, dword, qword }
			bt word ptr [string + index - 1], 7

			; non_last += carry_flag
			adc non_last, 0

			loop cycle

	;******************** cycle - end *************************

		; result (length_in_bytes in rax) = length_in_bytes - non_last
		sub length_in_bytes, non_last

	exit:

		; restore non-volatile registers
		pop r12

		ret

	sueuf_length_in_symbols ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







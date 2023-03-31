_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" byte * memory_search(const byte * memory, const uint memory_length, const byte * search, const uint search_length);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC memory_search
	memory_search PROC

				; assign aliases of arguments
				memory_ TEXTEQU <rcx>
				memory_length TEXTEQU <rdx>
				search TEXTEQU <r8>
				search_length TEXTEQU <r9>

		; save non-volatile registers
		push rsi
		push rdi

		; if(memory_length < search_length) return null;
		cmp memory_length, search_length
		jb zero

				; rdx - reassign for "last"
				memory_length TEXTEQU <undef>
				last TEXTEQU <rdx>

		; const byte * last = memory + memory_length - search_length;
		sub last, search_length
		add last, memory_

				; r10 - assign for "segments"
				segments TEXTEQU <r10>
				; r11 - assign for "residue"
				residue TEXTEQU <r11>

		; uint segments = search_length / sizeof(uint);
		mov segments, search_length
		shr segments, 3

		; uint residue = search_length % sizeof(uint);
		mov residue, search_length
		and residue, 7

		; search_length = memory_ (before reassign)
		mov search_length, memory_

				; r9 - reassign for "memory"
				search_length TEXTEQU <undef>
				memory_ TEXTEQU <undef>
				memory_ TEXTEQU <r9>

	;************************* search cycle *****************************

			; for(; memory <= last; memory++){

	search_cycle:

					; rsi - assign for "source"
					source TEXTEQU <rsi>
					; rdi - assign for "destination"
					destination TEXTEQU <rdi>

			; source = search
			mov source, search
			; destination = memory
			mov destination, memory_

					; rcx - assign for "counter" in REP
					counter TEXTEQU <rcx>

			; counter = segments
			mov counter, segments

			; set Zero Flag to 0 - for case (segments == 0) - cmpsq is not executed in this case
			xor rax, rax

			; repeat "cmpsq" segments times or until non-equal segment found
			repe cmpsq

			; if(non-equal segment found) goto continue;
			jne continue

			; counter = residue
			mov counter, residue

			; repeat "cmpsb" residue times or until non-equal byte found
			repe cmpsb

			; if(non-equal byte found) goto continue;
			jne continue

			; result = memory
			mov rax, memory_
			jmp exit

	continue:

			; memory++
			inc memory_
			; if(memory <= last) goto search_cycle
			cmp memory_, last
			jbe search_cycle

	;********************** search cycle - end **************************

	zero:

		; result = null
		xor rax, rax

	exit:

		; restore non-volatile registers
		pop rdi
		pop rsi

		ret

	memory_search ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







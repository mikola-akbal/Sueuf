; void * memset(void * dest, int c, size_t count);
EXTERN memset: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;-------------------------------------------------------------------------------------------------------------------------------
; extern "C" void * memset_wrapped(void * dest, int c, uint count);
;-------------------------------------------------------------------------------------------------------------------------------
	PUBLIC memset_wrapped
	memset_wrapped PROC

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate registers shadow area
		sub rsp, 4 * 8
		; align rsp to 16 bytes boundary
		and rsp, not 15

		; memset(dest, c, count);
		call memset

		; restore rbp and rsp
		mov rsp, rbp
		pop rbp

		ret

	memset_wrapped ENDP
;-------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







; void * memcpy(void * dest, const void * src, size_t count);
EXTERN memcpy: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;-------------------------------------------------------------------------------------------------------------------------------
; extern "C" void * memcpy_wrapped(void * dest, const void * src, uint count);
;-------------------------------------------------------------------------------------------------------------------------------
	PUBLIC memcpy_wrapped
	memcpy_wrapped PROC

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate registers shadow area
		sub rsp, 4 * 8
		; align rsp to 16 bytes boundary
		and rsp, not 15

		; memcpy(dest, src, count);
		call memcpy

		; restore rbp and rsp
		mov rsp, rbp
		pop rbp

		ret

	memcpy_wrapped ENDP
;-------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







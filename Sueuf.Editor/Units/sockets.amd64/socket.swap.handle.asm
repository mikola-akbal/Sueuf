_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;-------------------------------------------------------------------------------------------------------------------------------
; extern "C" socket_handle socket_swap_handle(const socket_handle socket);
;-------------------------------------------------------------------------------------------------------------------------------
	PUBLIC socket_swap_handle
	socket_swap_handle PROC

		; if(socket == null) goto invalid_socket
		test rcx, rcx
		jz invalid_socket

		; if(socket == invalid_socket) goto null
		cmp rcx, 0FFFFFFFFFFFFFFFFh
		je null

		; else - result = socket
		mov rax, rcx
		ret

	invalid_socket:

		; result = invalid_socket
		mov rax, 0FFFFFFFFFFFFFFFFh
		ret

	null:

		; result = null
		xor rax, rax
		ret

	socket_swap_handle ENDP
;-------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







#pragma once

#include "generic.h"




/* WinNT.h: typedef PVOID HANDLE; */
typedef generic * file_handle;




/*	WinNT.h: #define GENERIC_READ  (0x80000000L)
			 #define GENERIC_WRITE (0x40000000L)
*/
#define access_read  (0x80000000)
#define access_write (0x40000000)
#define access_read_write (access_read | access_write)




/*	WinNT.h: #define FILE_SHARE_READ   0x00000001
			 #define FILE_SHARE_WRITE  0x00000002
			 #define FILE_SHARE_DELETE 0x00000004
*/
#define share_none   (0x00000000)
#define share_read   (0x00000001)
#define share_write  (0x00000002)
#define share_delete (0x00000004)




file_handle file_open(const wchar_t * path, const uint32 access, const uint32 share, bool executing_of_error = false);

bool file_get_length(const wchar_t * path, uint64 * length, bool executing_of_error = false);




bool does_file_exist(const wchar_t * path, bool * exist, bool executing_of_error = false);

bool does_folder_exist(const wchar_t * path, bool * exist);




bool file_remove(const wchar_t * path, bool executing_of_error = false);




/// <summary>
/// Moves an existing file or a directory, including its children
/// </summary>
bool file_move(const wchar_t * existing_path, const wchar_t * new_path, bool executing_of_error = false);




bool folder_create_if_doesnt_exist(const wchar_t * path);

bool set_current_folder(const wchar_t * path);




typedef struct {
	wchar_t * file_name;
	bool is_folder;
} file_information_structure;

typedef bool (*file_information_callback)(const file_information_structure * file_information);

/* folder - with terminating slash, filter - "*" or another, callback is called for every matching file in the folder */
bool files_find(const wchar_t * folder, const wchar_t * filter, const file_information_callback callback);




/*	WinBase.h: #define FILE_BEGIN   0
			   #define FILE_CURRENT 1
			   #define FILE_END     2
*/
enum file_position { file_begin = 0, file_current = 1, file_end = 2 };

bool file_set_position(file_handle file, const file_position position, const int64 offset, bool executing_of_error = false);




bool file_get_length(file_handle file, uint64 * length, bool executing_of_error = false);

bool file_set_length(file_handle file, const uint64 length);




bool file_read(file_handle file, byte * buffer, const uint32 length, uint32 * bytes_read);

bool file_write(file_handle file, const byte * buffer, const uint32 length, bool executing_of_error = false);




bool file_close(file_handle file, bool executing_of_error = false);




/*************************************************************************************************************************/
/********************************************* Communication ports *******************************************************/
/*************************************************************************************************************************/

/*	WinBase.h:	#define DTR_CONTROL_DISABLE   0x00
				#define DTR_CONTROL_ENABLE    0x01
				#define DTR_CONTROL_HANDSHAKE 0x02
*/

/* The DTR (data-terminal-ready) flow control */
enum enum_dtr_control {
	/* Disables the DTR line when the device is opened and leaves it disabled */
	dtr_control_disable = 0x00,
	/* Enables the DTR line when the device is opened and leaves it on */
	dtr_control_enable = 0x01,
	/* Enables DTR handshaking.
	   If handshaking is enabled, it is an error for the application to adjust
	   the line by using the EscapeCommFunction function.
	*/
	dtr_control_handshake = 0x02
};

/*	WinBase.h:	#define RTS_CONTROL_DISABLE    0x00
				#define RTS_CONTROL_ENABLE     0x01
				#define RTS_CONTROL_HANDSHAKE  0x02
				#define RTS_CONTROL_TOGGLE     0x03
*/

/* The RTS (request-to-send) flow control */
enum enum_rts_control {
	/* Disables the RTS line when the device is opened and leaves it disabled */
	rts_control_disable = 0x00,
	/* Enables the RTS line when the device is opened and leaves it on */
	rts_control_enable = 0x01,
	/* Enables RTS handshaking. The driver raises the RTS line when the "type-ahead" (input) buffer
	   is less than one-half full and lowers the RTS line when the buffer is more than three-quarters full.
	   If handshaking is enabled, it is an error for the application to adjust the line by using the
	   EscapeCommFunction function.
	*/
	rts_control_handshake = 0x02,
	/* Specifies that the RTS line will be high if bytes are available for transmission.
	   After all buffered bytes have been sent, the RTS line will be low.
	*/
	rts_control_toggle = 0x03
};

/*	WinBase.h:	#define NOPARITY    0
				#define ODDPARITY   1
				#define EVENPARITY  2
				#define MARKPARITY  3
				#define SPACEPARITY 4
*/

/* The parity scheme to be used */
enum enum_parity { no_parity = 0, odd_parity = 1, even_parity = 2, mark_parity = 3, space_parity = 4 };

/*	WinBase.h:	#define ONESTOPBIT   0
				#define ONE5STOPBITS 1
				#define TWOSTOPBITS  2
*/

/* The number of stop bits to be used */
enum enum_stop_bits { one_stop_bit = 0, one_and_half_stop_bits = 1, two_stop_bits = 2 };

typedef struct {
	/* The baud rate at which the communications device operates.
	   This member can be an actual baud rate value, or one of the standard values: 110, 300, 600, 1200 etc.
	*/
	uint32 baud_rate;

	/* If this member is "true", binary mode is enabled. Windows does not support non-binary mode transfers,
	   so this member must be "true".
	*/
	bool binary;

	/* If this member is "true", parity checking is performed and errors are reported */
	bool check_parity;

	/* If this member is "true", the CTS (clear-to-send) signal is monitored for output flow control.
	   If this member is "true" and CTS is turned off, output is suspended until CTS is sent again.
	*/
	bool outx_cts_flow;

	/* If this member is "true", the DSR (data-set-ready) signal is monitored for output flow control.
	   If this member is "true" and DSR is turned off, output is suspended until DSR is sent again.
	*/
	bool outx_dsr_flow;

	/* The DTR (data-terminal-ready) flow control */
	enum_dtr_control dtr_control;

	/* If this member is "true", the communications driver is sensitive to the state of the DSR signal.
	   The driver ignores any bytes received, unless the DSR modem input line is high.
	*/
	bool dsr_sensitivity;

	/* If this member is "true", transmission continues after the input buffer has come within "x_off_limit"
	   bytes of being full and the driver has transmitted the "x_off_char" character to stop receiving bytes.
	   If this member is "false", transmission does not continue until the input buffer is within "x_on_limit"
	   bytes of being empty and the driver has transmitted the "x_on_char" character to resume reception.
	*/
	bool tx_continue_on_x_off;

	/* Indicates whether XON/XOFF flow control is used during transmission.
	   If this member is "true", transmission stops when the "x_off_char" character is received and starts
	   again when the "x_on_char" character is received.
	*/
	bool out_x;

	/* Indicates whether XON/XOFF flow control is used during reception.
	   If this member is "true", the "x_off_char" character is sent when the input buffer comes within
	   "x_off_limit" bytes of being full, and the "x_on_char" character is sent when the input buffer comes
	   within "x_on_limit" bytes of being empty.
	*/
	bool in_x;

	/* Indicates whether bytes received with parity errors are replaced with the character specified
	   by the "error_char" member. If this member is "true" and the fParity member is "true", replacement occurs.
	*/
	bool use_error_char;

	/* If this member is "true", null bytes are discarded when received */
	bool discard_null_bytes;

	/* The RTS (request-to-send) flow control */
	enum_rts_control rts_control;

	/* If this member is "true", the driver terminates all read and write operations with an error status
	   if an error occurs. The driver will not accept any further communications operations until the
	   application has acknowledged the error by calling the ClearCommError function.
	*/
	bool abort_on_error;

	/* The minimum number of bytes allowed in the input buffer before flow control is activated to
	   inhibit the sender. Note that the sender may transmit characters after the flow control signal
	   has been activated, so this value should never be zero. This assumes that either XON/XOFF, RTS,
	   or DTR input flow control is specified in "in_x", "rts_control", or "dtr_control".
	*/
	uint16 x_on_limit;

	/* The maximum number of bytes allowed in the input buffer before flow control is activated to allow
	   transmission by the sender. This assumes that either XON/XOFF, RTS, or DTR input flow control is
	   specified in "in_x", "rts_control", or "dtr_control". The maximum number of bytes allowed is calculated
	   by subtracting this value from the size, in bytes, of the input buffer.
	*/
	uint16 x_off_limit;

	/* The number of bits in the bytes transmitted and received: 4-8 bits */
	uint8 byte_length;

	/* The parity scheme to be used */
	enum_parity parity;

	/* The number of stop bits to be used */
	enum_stop_bits stop_bits;

	/* The value of the XON character for both transmission and reception */
	char x_on_char;

	/* The value of the XOFF character for both transmission and reception */
	char x_off_char;

	/* The value of the character used to replace bytes received with a parity error */
	char error_char;

	/* The value of the character used to signal the end of data */
	char end_char;

	/* The value of the character used to signal an event */
	char event_char;
} comm_control_block;

bool comm_set_state(file_handle comm, const comm_control_block * control_block);
bool comm_set_timeouts(file_handle comm, const uint32 read_interval, const uint32 read_total_multiplier, const uint32 read_total_constant, const uint32 write_total_multiplier, const uint32 write_total_constant);
bool comm_setup_buffers(file_handle comm, const uint32 input, const uint32 output);

/*	WinBase.h: #define PURGE_TXABORT 0x0001
			   #define PURGE_RXABORT 0x0002
			   #define PURGE_TXCLEAR 0x0004
			   #define PURGE_RXCLEAR 0x0008
*/

/* Terminates all outstanding overlapped write operations and returns immediately,
   even if the write operations have not been completed.
*/
#define purge_tx_abort (0x0001)
/* Terminates all outstanding overlapped read operations and returns immediately,
   even if the read operations have not been completed.
*/
#define purge_rx_abort (0x0002)
/* Clears the output buffer (if the device driver has one) */
#define purge_tx_clear (0x0004)
/* Clears the input buffer (if the device driver has one) */
#define purge_rx_clear (0x0008)

bool comm_purge(file_handle comm, const uint32 flags);

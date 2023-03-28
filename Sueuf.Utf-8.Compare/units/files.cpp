#define _CRT_SECURE_NO_WARNINGS
#include <string.h>

#include "generic.h"
#include "errors.h"
#include "memory.h"
#include "strings.h"
#include "files.h"

/*	Windows: "_stat" functions in STATIC CRT have problems on Windows XP. Visual Studio Team sais: "This is not a bug".
	But they sets errno to EINVAL when file exists and arguments are correct. So, in fact, they don't work.
	Don't use it more. Use Windows functions instead.
*/

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
}




/* The same with Windows::INVALID_HANDLE_VALUE that can not be used because of type HANDLE inside macro */
#define invalid_handle_value ((file_handle)(-1))

/*	Improvement for better readability of code.
	Instead of "INVALID_HANDLE_VALUE" that scares by name "INVALID", we will use usual "null".
	So, instead of checking: if(file == invalid_file), you can check simply: if(!file).

	Realization of functions becomes a little bit more complicated, but other modules will use
	more friendly interface.
*/




/*	I am not sure about return value of CreateFile() - can it be null or not.
	It seems, not - because type HANDLE is a pointer.
	To be sure that functions work correctly, even when CreateFile() returns null as file HANDLE,
	let's swap this possible null with value INVALID_HANDLE_VALUE.

	You have to use this swap function as LAYER between interface functions of this module and Windows functions.

	You have to call it before returning handle value from Windows function,
	and do the same swap for incoming handles before calling Windows function.
*/
inlay
file_handle
swap_handle(const file_handle file){
	if(file == null) return invalid_handle_value;
	if(file == invalid_handle_value) return null;
	return file;
}




file_handle
file_open(const wchar_t * path, const uint32 access, const uint32 share, bool executing_of_error)
{
	if (access == access_read)
	{
		bool Существует;

		bool Результат = does_file_exist
		(
			path,					// const wchar_t * path
			&Существует,			// bool * exist
			executing_of_error		// bool executing_of_error
		);

		if (Результат == false)
		{
			if (executing_of_error == false)
			{
				error("file_open() - error in does_file_exist()");
			}

			return null;
		}

		if (Существует == false)
		{
			if (executing_of_error == false)
			{
				error(L"file_open() - file requested for reading only does not exist. path = \"", path, L"\"");
			}

			return null;
		}
	}




	Windows::HANDLE file = Windows::CreateFileW(path, access, share, null, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, null);

	if (file == invalid_handle_value)
	{
		if (executing_of_error == false)
		{
			error_last();

			error(L"file_open() - error in Windows::CreateFileW(). path = \"", path, L"\"");
		}

		return null;
	}

	return swap_handle(file);
}




bool
file_get_length(const wchar_t * path, uint64 * length, bool executing_of_error)
{
	Windows::WIN32_FILE_ATTRIBUTE_DATA Атрибуты;

	Windows::BOOL Результат = Windows::GetFileAttributesExW(path, Windows::GetFileExInfoStandard, &Атрибуты);

	if (!Результат)
	{
		if (executing_of_error == false)
		{
			error_last();

			error(L"file_get_length(wchar_t *) - error in Windows::GetFileAttributesExW(). path = \"", path, L"\"");
		}

		return false;
	}




	*((uint32 *)length + 0) = Атрибуты.nFileSizeLow;
	*((uint32 *)length + 1) = Атрибуты.nFileSizeHigh;

	return true;
}




bool
does_file_exist(const wchar_t * path, bool * exist, bool executing_of_error)
{
	Windows::WIN32_FILE_ATTRIBUTE_DATA attributes;

	Windows::BOOL Результат = Windows::GetFileAttributesExW(path, Windows::GetFileExInfoStandard, &attributes);

	if (Результат)
	{
		if (attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			*exist = false;
		}
		else
		{
			*exist = true;
		}

		return true;
	}




	Windows::DWORD Последняя_Ошибка = Windows::GetLastError();

	if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
		Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
	{
		*exist = false;

		return true;
	}

	if (executing_of_error == false)
	{
		error_last();

		error(L"does_file_exist() - error in Windows::GetFileAttributesExW(). path = \"", path, L"\"");
	}

	return false;
}




bool
does_folder_exist(const wchar_t * path, bool * exist){
	Windows::WIN32_FILE_ATTRIBUTE_DATA attributes;
	Windows::BOOL Результат = Windows::GetFileAttributesExW(path, Windows::GetFileExInfoStandard, &attributes);
	if(Результат){
		if(attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) *exist = true;
		else *exist = false;

		return true;
	}

	Windows::DWORD Последняя_Ошибка = Windows::GetLastError();
	if(Последняя_Ошибка == ERROR_FILE_NOT_FOUND || Последняя_Ошибка == ERROR_PATH_NOT_FOUND){
		*exist = false;
		return true;
	}

	error_last();
	error(L"does_folder_exist() - error in Windows::GetFileAttributesExW(). path = \"", path, L"\"");

	return false;
}




bool
file_remove(const wchar_t * path, bool executing_of_error)
{
	Windows::BOOL Результат = Windows::DeleteFileW(path);

	if (Результат)
	{
		return true;
	}




	Windows::DWORD Последняя_Ошибка = Windows::GetLastError();

	if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
		Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error(L"file_remove() - error in Windows::DeleteFileW(). path = \"", path, L"\"");
	}

	return false;
}




/// <summary>
/// Moves an existing file or a directory, including its children
/// </summary>
bool
file_move(const wchar_t * existing_path, const wchar_t * new_path, bool executing_of_error)
{
	Windows::BOOL Результат = Windows::MoveFile
	(
		existing_path,
		new_path
	);

	if (Результат)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error(L"file_move() - error in Windows::MoveFile(). existing_path = \"", existing_path, L"\". new_path = \"", new_path, L"\".");
	}

	return false;
}




bool
folder_create_if_doesnt_exist(const wchar_t * path){
	Windows::BOOL Результат = Windows::CreateDirectoryW(path, null);
	if(Результат) return true;

	if(Windows::GetLastError() == ERROR_ALREADY_EXISTS){
		Windows::WIN32_FILE_ATTRIBUTE_DATA attributes;
		Windows::BOOL Результат = Windows::GetFileAttributesExW(path, Windows::GetFileExInfoStandard, &attributes);
		if(!Результат){
			error_last();
			error(L"folder_create_if_doesnt_exist() - error in Windows::GetFileAttributesExW(). path = \"", path, L"\"");
			return false;
		}

		if(attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) return true;

		error(L"folder_create_if_doesnt_exist() - path \"", path, L"\" exists and it is a FILE (NOT folder)!");
		return false;
	}

	error_last();
	error(L"folder_create_if_doesnt_exist() - error in Windows::CreateDirectoryW(). path = \"", path, L"\"");
	return false;
}




bool
set_current_folder(const wchar_t * path){
	Windows::BOOL Результат = Windows::SetCurrentDirectoryW(path);
	if(Результат) return true;

	error_last();
	error(L"set_current_folder() - error in Windows::SetCurrentDirectoryW(). path = \"", path, L"\"");
	return false;
}




bool
files_find(const wchar_t * folder, const wchar_t * filter, const file_information_callback callback)
{
	bool Результат = false;

	wchar_t * buffer = null;
	Windows::HANDLE find_handle = invalid_handle_value;

	do {
		uint buffer_length = wcslen(folder) + wcslen(filter) + 1;
		buffer = (wchar_t *)memory_allocate(buffer_length * sizeof(wchar_t));
		if(!buffer){
			error("files_find() - error in memory_allocate()");
			break;
		}

		buffer[0] = 0;
		if(!wchar_t_append(buffer, buffer_length, folder)) { error("files_find() - error in wchar_t_append() - 1"); break; }
		if(!wchar_t_append(buffer, buffer_length, filter)) { error("files_find() - error in wchar_t_append() - 2"); break; }

		Windows::WIN32_FIND_DATAW find_data;

		find_handle = FindFirstFileW(buffer, &find_data);
		if(find_handle == invalid_handle_value){
			if(Windows::GetLastError() == ERROR_FILE_NOT_FOUND){
				Результат = true;
				break;
			}

			error_last();
			error("files_find() - error in FindFirstFileW()");
			break;
		}

		bool nested_break = false;
		while(true){
			/* To be sure that it is null-terminated */
			find_data.cFileName[MAX_PATH - 1] = 0;

			file_information_structure file_information;
			file_information.file_name = find_data.cFileName;

			if(find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) file_information.is_folder = true;
			else file_information.is_folder = false;

			if(!callback(&file_information)){
				error("files_find() - error in callback(&file_information)");
				nested_break = true;
				break;
			}

			Windows::BOOL Результат = FindNextFileW(find_handle, &find_data);
			if(!Результат){
				if(Windows::GetLastError() == ERROR_NO_MORE_FILES) break;

				error_last();
				error("files_find() - error in FindNextFileW()");
				nested_break = true;
				break;
			}
		}
		if(nested_break) break;

		Результат = true;

	} while(false);

	memory_free(buffer);

	if(find_handle != invalid_handle_value)
	{
		if(!Windows::FindClose(find_handle))
		{
			error_last();
			error("files_find() - error in FindClose()");
			Результат = false;
		}
	}

	return Результат;
}




bool
file_set_position(file_handle file, const file_position position, const int64 offset, bool executing_of_error)
{
	file = swap_handle(file);




	Windows::LARGE_INTEGER distance;

	distance.QuadPart = offset;




	Windows::BOOL Результат = Windows::SetFilePointerEx(file, distance, null, position);

	if (Результат)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error("file_set_position() - error in Windows::SetFilePointerEx()");
	}

	return false;
}




bool
file_get_length(file_handle file, uint64 * length, bool executing_of_error)
{
	file = swap_handle(file);

	Windows::LARGE_INTEGER file_length;

	Windows::BOOL Результат = Windows::GetFileSizeEx(file, &file_length);

	if (Результат)
	{
		*length = (uint64)file_length.QuadPart;

		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error("file_get_length(file_handle) - error in Windows::GetFileSizeEx()");
	}

	return false;
}




bool
file_set_length(file_handle file, const uint64 length){
	if(!file_set_position(file, file_begin, length)){
		error("file_set_length() - error in file_set_position()");
		return false;
	}

	/* Do it after call to file_set_position() for avoiding doubled swapping of handle */
	file = swap_handle(file);

	Windows::BOOL Результат = Windows::SetEndOfFile(file);
	if(Результат) return true;

	error_last();
	error("file_set_length() - error in Windows::SetEndOfFile()");
	return false;
}




bool
file_read(file_handle file, byte * buffer, const uint32 length, uint32 * bytes_read){
	file = swap_handle(file);

	Windows::DWORD number_of_bytes_read;
	Windows::BOOL Результат = Windows::ReadFile(file, buffer, length, &number_of_bytes_read, null);
	if(Результат){
		*bytes_read = number_of_bytes_read;
		return true;
	}

	error_last();
	error("file_read() - error in Windows::ReadFile()");
	return false;
}




bool
file_write(file_handle file, const byte * buffer, const uint32 length, bool executing_of_error)
{
	file = swap_handle(file);




	Windows::DWORD number_of_bytes_written;

	Windows::BOOL Результат = Windows::WriteFile(file, buffer, length, &number_of_bytes_written, null);

	if (!Результат)
	{
		if(executing_of_error == false)
		{
			error_last();

			error("file_write() - error in Windows::WriteFile()");
		}

		return false;
	}

	if (number_of_bytes_written != (uint32)length)
	{
		if (executing_of_error == false)
		{
			error("file_write() - number_of_bytes_written != length");
		}

		return false;
	}




	return true;
}




bool
file_close(file_handle file, bool executing_of_error)
{
	if (!file)
	{
		return true;
	}




	/* Do it after checking of handle by interface rules */
	file = swap_handle(file);




	Windows::BOOL Результат = Windows::CloseHandle(file);

	if (Результат)
	{
		return true;
	}




	if (executing_of_error == false)
	{
		error_last();

		error("file_close() - error in Windows::CloseHandle()");
	}

	return false;
}




bool
comm_set_state(file_handle comm, const comm_control_block * control_block){
	comm = swap_handle(comm);

	Windows::DCB windows_control_block;
	memset(&windows_control_block, 0, sizeof(windows_control_block));

	windows_control_block.DCBlength = sizeof(windows_control_block);
	windows_control_block.BaudRate = control_block->baud_rate;

	if(control_block->binary) windows_control_block.fBinary = TRUE;
	if(control_block->check_parity) windows_control_block.fParity = TRUE;
	if(control_block->outx_cts_flow) windows_control_block.fOutxCtsFlow = TRUE;
	if(control_block->outx_dsr_flow) windows_control_block.fOutxDsrFlow = TRUE;

	windows_control_block.fDtrControl = control_block->dtr_control;

	if(control_block->dsr_sensitivity) windows_control_block.fDsrSensitivity = TRUE;
	if(control_block->tx_continue_on_x_off) windows_control_block.fTXContinueOnXoff = TRUE;
	if(control_block->out_x) windows_control_block.fOutX = TRUE;
	if(control_block->in_x) windows_control_block.fInX = TRUE;
	if(control_block->use_error_char) windows_control_block.fErrorChar = TRUE;
	if(control_block->discard_null_bytes) windows_control_block.fNull = TRUE;

	windows_control_block.fRtsControl = control_block->rts_control;

	if(control_block->abort_on_error) windows_control_block.fAbortOnError = TRUE;

	/* "fDummy2" and "wReserved" are set to zero by memset() */
	/* windows_control_block.fDummy2 = 0; */
	/* windows_control_block.wReserved = 0; */

	windows_control_block.XonLim = control_block->x_on_limit;
	windows_control_block.XoffLim = control_block->x_off_limit;
	windows_control_block.ByteSize = control_block->byte_length;
	windows_control_block.Parity = control_block->parity;
	windows_control_block.StopBits = control_block->stop_bits;
	windows_control_block.XonChar = control_block->x_on_char;
	windows_control_block.XoffChar = control_block->x_off_char;
	windows_control_block.ErrorChar = control_block->error_char;
	windows_control_block.EofChar = control_block->end_char;
	windows_control_block.EvtChar = control_block->event_char;

	/* "wReserved1" is set to zero by memset() */
	/* windows_control_block.wReserved1 = 0; */

	Windows::BOOL Результат = Windows::SetCommState(comm, &windows_control_block);
	if(!Результат){
		error_last();
		error("comm_set_state() - error in Windows::SetCommState()");
		return false;
	}

	return true;
}




bool
comm_set_timeouts(file_handle comm, const uint32 read_interval, const uint32 read_total_multiplier, const uint32 read_total_constant, const uint32 write_total_multiplier, const uint32 write_total_constant){
	comm = swap_handle(comm);

	Windows::COMMTIMEOUTS timeouts;
	timeouts.ReadIntervalTimeout = read_interval;
	timeouts.ReadTotalTimeoutMultiplier = read_total_multiplier;
	timeouts.ReadTotalTimeoutConstant = read_total_constant;
	timeouts.WriteTotalTimeoutMultiplier = write_total_multiplier;
	timeouts.WriteTotalTimeoutConstant = write_total_constant;

	Windows::BOOL Результат = Windows::SetCommTimeouts(comm, &timeouts);
	if(!Результат){
		error_last();
		error("comm_set_timeouts() - error in Windows::SetCommTimeouts()");
		return false;
	}

	return true;
}




bool
comm_setup_buffers(file_handle comm, const uint32 input, const uint32 output){
	comm = swap_handle(comm);

	Windows::BOOL Результат = Windows::SetupComm(comm, input, output);
	if(!Результат){
		error_last();
		error("comm_setup_buffers() - error in Windows::SetupComm()");
		return false;
	}

	return true;
}




bool
comm_purge(file_handle comm, const uint32 flags){
	comm = swap_handle(comm);

	Windows::BOOL Результат = Windows::PurgeComm(comm, flags);
	if(!Результат){
		error_last();
		error("comm_purge() - error in Windows::PurgeComm()");
		return false;
	}

	return true;
}

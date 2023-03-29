#include "stdafx.h"
#include "Sueuf.Editor.h"

#include "..\common\generic.h"
#include "..\units\files\files.h"
#include "..\units\memory\memory.h"
#include "..\units\sueuf\sueuf.h"
#include "..\units\errors\errors.h"
#include "..\units\executable\executable.h"
#include "..\units\crt\crt.h"
#include "..\units\ini\ini.h"
#include "..\units\strings\strings.h"
#include "..\units\window.functions\window.functions.h"

static
HINSTANCE
instance_handle = null;

static
HWND
main_window = null;

static
HWND
content_edit = null;

#define content_edit_id (888)

#define path_buffer_length (4 * 1024)

static
wchar_t *
path_buffer = null;

#define ini_buffer_length (4 * 1024)

static
wchar_t *
ini_file_name = null;

static
bool
initialize(){
	crt_initialize();

	errors_initialize();
	if(!executable_initialize()) return false;
	windows_initialize();

	path_buffer = (wchar_t *)memory_allocate(path_buffer_length * sizeof(wchar_t));
	if(!path_buffer){
		error("initialize() - error in memory_allocate() - 1");
		return false;
	}

	path_buffer[0] = 0;

	ini_file_name = (wchar_t *)memory_allocate(ini_buffer_length * sizeof(wchar_t));
	if(!ini_file_name){
		error("initialize() - error in memory_allocate() - 2");
		return false;
	}

	ini_file_name[0] = 0;

	if(!wchar_t_append(ini_file_name, ini_buffer_length, executable->folder)){
		error("initialize() - error in wchar_t_append() - 1");
		return false;
	}
	if(!wchar_t_append(ini_file_name, ini_buffer_length, L"Sueuf.Editor.ini")){
		error("initialize() - error in wchar_t_append() - 2");
		return false;
	}

	return true;
}

static
proc
release(){
	memory_free(path_buffer);
	memory_free(ini_file_name);

	executable_release();
	errors_release();
}

static
bool
is_modified(){
	LRESULT result = SendMessageW(content_edit, EM_GETMODIFY, 0, 0);
	if(result) return true;
	return false;
}

static
proc
set_modified(bool value){
	WPARAM wParam;
	if(value) wParam = TRUE;
	else wParam = FALSE;
	SendMessageW(content_edit, EM_SETMODIFY, wParam, 0);
}

static
proc
update_title(){
	wchar_t * buffer = null;

	do {
		buffer = (wchar_t *)memory_allocate(path_buffer_length * sizeof(wchar_t));
		if(!buffer){
			error("main_window_update_title() - error in memory_allocate()");
			break;
		}

		buffer[0] = 0;

		if(path_buffer[0]){
			if(!wchar_t_append(buffer, path_buffer_length, path_buffer)){
				error("main_window_update_title() - error in wchar_t_append() - 1");
				break;
			}
		}
		else {
			if(!wchar_t_append(buffer, path_buffer_length, L"blank")){
				error("main_window_update_title() - error in wchar_t_append() - 2");
				break;
			}
		}

		if(is_modified()){
			if(!wchar_t_append(buffer, path_buffer_length, L" *")){
				error("main_window_update_title() - error in wchar_t_append() - 3");
				break;
			}
		}

		SetWindowTextW(main_window, buffer);
	} while(null);

	memory_free(buffer);
}

static
proc
load(){
	file_handle file = null;
	sueuf * sueuf_buffer = null;
	wchar_t * wchar_t_buffer = null;

	do {
		file = file_open(path_buffer, access_read, share_read);
		if(!file){
			error(L"load() - error in file_open(access_read). path_buffer = \"", path_buffer, L"\"");
			break;
		}

		uint64 length64;
		if(!file_get_length(file, &length64)){
			error("load() - error in file_get_length(file, &length)");
			break;
		}

		uint32 length = (uint32)length64;

		sueuf_buffer = (sueuf *)memory_allocate(length + 2 * sizeof(byte)); /* Additional space for terminating null characters */
		if(!sueuf_buffer){
			error("load() - error in memory_allocate() - 1");
			break;
		}

		uint32 bytes_read;
		if(!file_read(file, (byte *)sueuf_buffer, length, &bytes_read)){
			error("load() - error in file_read(file, (byte *)sueuf_buffer, length, &bytes_read)");
			break;
		}

		if(bytes_read != length){
			error("load() - bytes_read != length");
			break;
		}

		/* Terminating null characters */
		*((byte *)sueuf_buffer + length + 0) = 0;
		*((byte *)sueuf_buffer + length + 1) = 0;

		uint wchar_t_buffer_length = sueuf_length_in_symbols(sueuf_buffer) * 2 + 1;
		wchar_t_buffer = (wchar_t *)memory_allocate(wchar_t_buffer_length * sizeof(wchar_t));
		if(!wchar_t_buffer){
			error("load() - error in memory_allocate() - 2");
			break;
		}

		if(!convert_sueuf_to_utf_16_le(sueuf_buffer, wchar_t_buffer, wchar_t_buffer_length)){
			error("load() - error in convert_sueuf_to_utf_16_le()");
		}

		SetWindowTextW(content_edit, wchar_t_buffer);
		set_modified(false);
		update_title();

		break;
	} while(true);

	memory_free(wchar_t_buffer);
	memory_free(sueuf_buffer);
	file_close(file);
}

static
proc
save(){
	file_handle file = null;
	wchar_t * wchar_t_buffer = null;
	sueuf * sueuf_buffer = null;

	do {
		file = file_open(path_buffer, access_write, share_none);
		if(!file){
			error(L"save() - error in file_open(access_write). path_buffer = \"", path_buffer, L"\"");
			break;
		}

		if(!file_set_length(file, 0)){
			error("save() - error in file_set_length(file, 0)");
			break;
		}

		int content_length = GetWindowTextLengthW(content_edit);
		if(!content_length){
			if(GetLastError()){
				error_last();
				error("save() - error in GetWindowTextLengthW(content_edit)");
			}
			break;
		}

		content_length++;

		wchar_t_buffer = (wchar_t *)memory_allocate(content_length * sizeof(wchar_t));
		if(!wchar_t_buffer){
			error("save() - error in memory_allocate() - 1");
			break;
		}

		int count = GetWindowTextW(content_edit, wchar_t_buffer, content_length);
		if(count <= 0){
			error_last();
			error("save() - error in GetWindowTextW(content_edit, wchar_t_buffer, content_length)");
			break;
		}

		if(count > content_length) count = content_length;

		uint sueuf_buffer_length = (uint)(count * 3);
		sueuf_buffer = (sueuf *)memory_allocate(sueuf_buffer_length);
		if(!sueuf_buffer){
			error("save() - error in memory_allocate() - 2");
			break;
		}

		if(!convert_utf_16_le_to_sueuf(wchar_t_buffer, sueuf_buffer, sueuf_buffer_length)){
			error("save() - error in convert_utf_16_le_to_sueuf(wchar_t_buffer, sueuf_buffer, sueuf_buffer_length)");
		}

		if(!file_write(file, (byte *)sueuf_buffer, (uint32)sueuf_length_in_bytes(sueuf_buffer))){
			error("save() - error in file_write()");
			break;
		}

		set_modified(false);
		update_title();
	} while(null);

	memory_free(sueuf_buffer);
	memory_free(wchar_t_buffer);
	file_close(file);
}

static
bool
open_dialog(){
	OPENFILENAME ofn;
	memset(&ofn, 0, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = main_window;
	ofn.lpstrFilter = L"SUEUF files (*.sueuf)\0*.sueuf\0all files (*.*)\0*.*\0\0";
	ofn.nFilterIndex = 1;
	ofn.lpstrFile = path_buffer;
	ofn.nMaxFile = path_buffer_length;
	ofn.lpstrTitle = L"open file";
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
	if(GetOpenFileNameW(&ofn)) return true;
	return false;
}

static
bool
save_dialog() {
	OPENFILENAME ofn;
	memset(&ofn, 0, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = main_window;
	ofn.lpstrFilter = L"SUEUF files (*.sueuf)\0*.sueuf\0all files (*.*)\0*.*\0\0";
	ofn.lpstrDefExt = L"sueuf";
	ofn.nFilterIndex = 1;
	ofn.lpstrFile = path_buffer;
	ofn.nMaxFile = path_buffer_length;
	ofn.lpstrTitle = L"save file";
	ofn.Flags = OFN_OVERWRITEPROMPT;
	if(GetSaveFileNameW(&ofn)) return true;
	return false;
}

static
proc
new_blank(){
	SetWindowTextA(content_edit, "");
	path_buffer[0] = 0;
	update_title();
}

static
bool
save_with_dialog_if_need_it() {
	if(wcslen(path_buffer)){
		if(is_modified()) save();
		return true;
	}

	if(save_dialog()){
		SetWindowTextW(main_window, path_buffer);
		save();
		return true;
	}

	return false;
}

static
wchar_t *
about_content = L"\
This program is for editing text files in SUEUF format (Simple Unique Extensible Unicode Format).\r\n\r\n\
This program is provided \"AS IS\" without any explicit or implicit warranties.\r\n\r\n\
Program is in public domain.\
";

static
INT_PTR
CALLBACK
about(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam) {
	UNREFERENCED_PARAMETER(lParam);

	switch(message){
		case WM_INITDIALOG:
		{
			if(!window_set_standard_font(hDlg)){
				error("about() : WM_INITDIALOG - error in window_set_standard_font()");
			}

			if(!SetDlgItemTextW(hDlg, IDE_ABOUT, about_content)){
				error_last();
				error("about() : WM_INITDIALOG - error in SetDlgItemTextW()");
			}

			return TRUE;
		}
		case WM_COMMAND:
		{
			WORD notification = HIWORD(wParam);
			WORD identifier = LOWORD(wParam);

			if(notification == BN_CLICKED){
				if(identifier == IDOK){
					EndDialog(hDlg, 0);
					return TRUE;
				}
			}

			break;
		}
		case WM_CLOSE:
		{
			EndDialog(hDlg, 0);
			return TRUE;
		}
	}

	return FALSE;
}

static
proc
window_state_save(){
	RECT rectangle;
	if(!get_window_normal_placement(main_window, &rectangle)){
		error("window_state_save() - error in get_window_normal_placement()");
		return;
	}

	if(!ini_write_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"x", rectangle.left)) { error("save_position() - error in ini_write_uint32() - 1"); return; }
	if(!ini_write_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"y", rectangle.top)) { error("save_position() - error in ini_write_uint32() - 2"); return; }
	if(!ini_write_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"width", rectangle.right - rectangle.left)) { error("save_position() - error in ini_write_uint32() - 3"); return; }
	if(!ini_write_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"height", rectangle.bottom - rectangle.top)) { error("save_position() - error in ini_write_uint32() - 4"); return; }
}

/* Restore last window position and size */
static
proc
window_state_restore(){
	uint32 x;
	uint32 y;
	uint32 width;
	uint32 height;

	if(!ini_read_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"x", &x)) x = 0;
	if(!ini_read_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"y", &y)) y = 0;
	if(!ini_read_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"width", &width)) width = 0;
	if(!ini_read_uint32(ini_file_name, (sueuf *)"last", (sueuf *)"height", &height)) height = 0;

	if(width && height){
		if(!window_set_size(main_window, width, height)){
			error("window_state_restore() - error in window_set_size()");
		}
	}

	if(x && y){
		if(!window_set_position(main_window, x, y)){
			error("window_state_restore() - error in window_set_position()");
		}
	}
	else {
		if(!window_screen_center(main_window)){
			error("window_state_restore() - error in window_screen_center()");
		}
	}
}

static
LRESULT
CALLBACK
window_procedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam){
	switch(message){
		case WM_SYSCOMMAND:
		{

//WORD notification = HIWORD(wParam);
//WORD identifier = LOWORD(wParam);

//if(notification == BN_CLICKED) error_uint64("WM_SYSCOMMAND notification == BN_CLICKED == ", BN_CLICKED);
//else if(notification == EN_CHANGE) error_uint64("WM_SYSCOMMAND notification == EN_CHANGE == ", EN_CHANGE);
//else error_uint64("WM_SYSCOMMAND notification = ", notification);

//if(identifier == content_edit_id) error_uint64("WM_SYSCOMMAND identifier == content_edit_id == ", content_edit_id);
//else if(identifier == IDM_FILE_SAVE) error_uint64("WM_SYSCOMMAND identifier == IDM_FILE_SAVE == ", IDM_FILE_SAVE);
//else if(identifier == IDM_FILE_NEW) error_uint64("WM_SYSCOMMAND identifier == IDM_FILE_NEW == ", IDM_FILE_NEW);
//else if(identifier == IDM_FILE_EXIT) error_uint64("WM_SYSCOMMAND identifier == IDM_FILE_EXIT == ", IDM_FILE_EXIT);
//else error_uint64("WM_SYSCOMMAND identifier = ", identifier);

//error("WM_SYSCOMMAND **************************************");

			break;
		}
		case WM_COMMAND:
		{
			WORD notification = HIWORD(wParam);
			WORD identifier = LOWORD(wParam);

//if(notification == BN_CLICKED) error_uint64("WM_COMMAND notification == BN_CLICKED == ", BN_CLICKED);
//else if(notification == EN_CHANGE) error_uint64("WM_COMMAND notification == EN_CHANGE == ", EN_CHANGE);
//else error_uint64("WM_COMMAND notification = ", notification);
//
//if(identifier == content_edit_id) error_uint64("WM_COMMAND identifier == content_edit_id == ", content_edit_id);
//else if(identifier == IDM_FILE_SAVE) error_uint64("WM_COMMAND identifier == IDM_FILE_SAVE == ", IDM_FILE_SAVE);
//else if(identifier == IDM_FILE_NEW) error_uint64("WM_COMMAND identifier == IDM_FILE_NEW == ", IDM_FILE_NEW);
//else if(identifier == IDM_FILE_EXIT) error_uint64("WM_COMMAND identifier == IDM_FILE_EXIT == ", IDM_FILE_EXIT);
//else error_uint64("WM_COMMAND identifier = ", identifier);
//
//error("WM_COMMAND **************************************");

			if(notification == BN_CLICKED){
				switch(identifier){
					case IDM_FILE_NEW:
					{
						if(is_modified()){
							int answer = MessageBoxW(hWnd, L"Text is modified. Save before open new blank?", L"Question", MB_YESNOCANCEL | MB_ICONEXCLAMATION);
							if(answer == IDCANCEL) break;
							if(answer == IDYES) if(!save_with_dialog_if_need_it()) break;
						}
						new_blank();
						break;
					}
					case IDM_FILE_OPEN:
					{
						if(is_modified()){
							int answer = MessageBoxW(hWnd, L"Text is modified. Save before open another?", L"Question", MB_YESNOCANCEL | MB_ICONEXCLAMATION);
							if(answer == IDCANCEL) break;
							if(answer == IDYES) if(!save_with_dialog_if_need_it()) break;
						}
						if(open_dialog()) load();
						break;
					}
					case IDM_FILE_SAVE:
					{
						save_with_dialog_if_need_it();
						break;
					}
					case IDM_FILE_EXIT:
					{
						SendMessageW(hWnd, WM_CLOSE, 0, 0);
						break;
					}
					case IDM_HELP_ABOUT:
					{
						DialogBoxW(instance_handle, MAKEINTRESOURCE(IDD_ABOUT), hWnd, about);
						break;
					}
				}
			}
			else if(notification == EN_CHANGE){
				if(identifier == content_edit_id){
					update_title();
					break;
				}
			}

			break;
		}//WM_COMMAND
		case WM_SIZE:
		{
			uint16 width = LOWORD(lParam);
			uint16 height = HIWORD(lParam);
			SetWindowPos(content_edit, HWND(0), 0, 0, width - 8, height - 8, SWP_NOOWNERZORDER | SWP_NOMOVE);
			break;
		}
		case WM_CLOSE:
		{
			if(is_modified()){
				int answer = MessageBoxW(hWnd, L"Text is modified. Save before exit?", L"Question", MB_YESNOCANCEL | MB_ICONEXCLAMATION);
				if(answer == IDCANCEL) break;
				if(answer == IDYES) if(!save_with_dialog_if_need_it()) break;
			}

			window_state_save();

			DestroyWindow(hWnd);
			break;
		}
		case WM_DESTROY:
		{
			PostQuitMessage(0);
			break;
		}
	}

	return DefWindowProcW(hWnd, message, wParam, lParam);
}

static
bool
create_window(int nCmdShow){
	const uint32 buffer_length = 256;
	wchar_t * title = L"blank";
	wchar_t window_class[buffer_length];

    LoadStringW(instance_handle, IDC_SUEUF_EDITOR, window_class, buffer_length);

	WNDCLASSEXW WindowClass;
	WindowClass.cbSize = sizeof(WNDCLASSEX);
	WindowClass.style = CS_HREDRAW | CS_VREDRAW;
	WindowClass.lpfnWndProc = window_procedure;
	WindowClass.cbClsExtra = 0;
	WindowClass.cbWndExtra = 0;
	WindowClass.hInstance = instance_handle;
	WindowClass.hIcon = LoadIconW(instance_handle, MAKEINTRESOURCE(IDI_SUEUF_EDITOR));
	WindowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
	WindowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WindowClass.lpszMenuName = MAKEINTRESOURCEW(IDC_SUEUF_EDITOR);
	WindowClass.lpszClassName = window_class;
	WindowClass.hIconSm = LoadIconW(instance_handle, MAKEINTRESOURCE(IDI_SUEUF_EDITOR));

	ATOM result = RegisterClassExW(&WindowClass);
	if(!result){
		error("create_window() - error in RegisterClassExW()");
		return false;
	}

	main_window = CreateWindowW(window_class, title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, instance_handle, nullptr);
	if(!main_window){
		error("create_window() - error in CreateWindowW() - 1");
		return false;
	}

	content_edit = CreateWindowW(L"EDIT", L"", WS_CHILD | ES_MULTILINE | ES_WANTRETURN | WS_HSCROLL | WS_VSCROLL | ES_AUTOHSCROLL, 4, 4, 400, 400, main_window, (HMENU)content_edit_id, instance_handle, nullptr);
	if(!content_edit){
		error("create_window() - error in CreateWindowW() - 2");
		return false;
	}

	if(!window_set_standard_font(main_window)){
		error("create_window() - error in window_set_standard_font()");
	}

	window_state_restore();

	ShowWindow(main_window, nCmdShow);
	UpdateWindow(main_window);

	ShowWindow(content_edit, SW_SHOWNA);
	UpdateWindow(content_edit);

	return true;
}

static
proc
load_command_line(const wchar_t * command_line){
	uint length = wcslen(command_line);
	if(length){
		if(length >= path_buffer_length) length = path_buffer_length - 1;

		/* Remove " in ""D:\m.server\m.server.ini"" */
		uint begin = 0;
		while(true){
			if(begin >= length) break;
			if(command_line[begin] != L'\"') break;
			begin++;
		}

		uint end = length - 1;
		while(true){
			if(command_line[end] != L'\"') break;
			if(end == 0) break;
			end--;
		}

		if(begin <= end){
			length = end - begin + 1;
			memcpy(path_buffer, command_line + begin, length * sizeof(wchar_t));
			path_buffer[length] = 0;
			load();
		}
	}
}

int
APIENTRY
wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow){
	UNREFERENCED_PARAMETER(hPrevInstance);

	instance_handle = hInstance;

	if(!initialize()){
		error("wWinMain() - error in initialize()");
		return 0;
	}

	if(!create_window(nCmdShow)){
		error("wWinMain() - error in create_window()");
		return 0;
	}

	load_command_line(lpCmdLine);

	HACCEL accelerators_table = LoadAcceleratorsW(instance_handle, MAKEINTRESOURCE(IDC_SUEUF_EDITOR));
	if(!accelerators_table){
		error_last();
		error("wWinMain() - error in LoadAcceleratorsW()");
		return 0;
	}

	MSG message;
	while(GetMessageW(&message, nullptr, 0, 0)){
		if(!TranslateAcceleratorW(message.hwnd, accelerators_table, &message)){
			TranslateMessage(&message);
			DispatchMessageW(&message);
		}
	}

	release();

	return (int)message.wParam;
}

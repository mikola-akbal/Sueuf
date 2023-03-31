#include "framework.h"

#include "generic.h"
#include "errors.h"
#include "strings.h"
#include "window.functions.h"

#include <stdio.h>




static
bool
Инициализировано = false;




static
HFONT
Стандартный_Шрифт = null;




#pragma comment(lib, "comctl32.lib")




static
proc
Инициализировать_Если_Это_Ещё_Не_Сделано()
{
	if (Инициализировано == true)
	{
		return;
	}




	INITCOMMONCONTROLSEX Структура;

	Структура.dwSize = sizeof(INITCOMMONCONTROLSEX);

	Структура.dwICC = ICC_PROGRESS_CLASS;

	if (!InitCommonControlsEx(&Структура))
	{
		error_last();

		error("window.functions::Инициализировать_Если_Это_Ещё_Не_Сделано() - error in InitCommonControlsEx()");
	}




	Стандартный_Шрифт = CreateFontW(0, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Courier New");

	if (Стандартный_Шрифт == null)
	{
		error_last();

		error("window.functions::Инициализировать_Если_Это_Ещё_Не_Сделано() - error in CreateFontW()");
	}




	Инициализировано = true;
}




bool
window_set_position(HWND window, const uint32 x, const uint32 y)
{
	if(!SetWindowPos(window, HWND(0), x, y, 0, 0, SWP_NOOWNERZORDER | SWP_NOSIZE))
	{
		error_last();
		error("set_window_position() - error in SetWindowPos()");
		return false;
	}

	return true;
}




bool
window_set_size(HWND window, const uint32 width, const uint32 height)
{
	if(!SetWindowPos(window, HWND(0), 0, 0, width, height, SWP_NOOWNERZORDER | SWP_NOMOVE))
	{
		error_last();
		error("set_window_size() - error in SetWindowPos()");
		return false;
	}

	return true;
}




bool
window_set_position_and_size(HWND window, const uint32 x, const uint32 y, const uint32 width, const uint32 height)
{
	if(!SetWindowPos(window, HWND(0), x, y, width, height, SWP_NOOWNERZORDER))
	{
		error_last();
		error("set_window_position_and_size() - error in SetWindowPos()");
		return false;
	}

	return true;
}




bool
get_screen_rectangle(RECT * rectangle)
{
	HWND screen = GetDesktopWindow();
	if(!screen)
	{
		error_last();
		error("get_screen_rectangle() - error in GetDesktopWindow()");
		return false;
	}

	if(!GetWindowRect(screen, rectangle))
	{
		error_last();
		error("get_screen_rectangle() - error in GetWindowRect()");
		return false;
	}

	return true;
}




bool
get_client_rectangle(const HWND window, RECT * rectangle){
	if(!GetClientRect(window, rectangle)){
		error_last();
		error("get_client_rectangle() - error in GetClientRect()");
		return false;
	}

	return true;
}




bool
get_window_rectangle(const HWND window, RECT * rectangle){
	if(!GetWindowRect(window, rectangle)){
		error_last();
		error("get_window_rectangle() - error in GetWindowRect()");
		return false;
	}

	return true;
}




bool
get_window_normal_placement(const HWND window, RECT * rectangle){
	WINDOWPLACEMENT structure;
	structure.length = sizeof(WINDOWPLACEMENT);

	if(!GetWindowPlacement(window, &structure)){
		error_last();
		error("get_window_normal_placement() - error in GetWindowPlacement()");
		return false;
	}

	rectangle->top = structure.rcNormalPosition.top;
	rectangle->bottom = structure.rcNormalPosition.bottom;
	rectangle->left = structure.rcNormalPosition.left;
	rectangle->right = structure.rcNormalPosition.right;

	return true;
}




bool
window_screen_center(HWND window){
	RECT screen_rectangle;
	if(!get_screen_rectangle(&screen_rectangle)) return false;

	RECT window_rectangle;
	if(!get_window_rectangle(window, &window_rectangle)) return false;

	uint32 x = (screen_rectangle.right - screen_rectangle.left) / 2 - (window_rectangle.right - window_rectangle.left) / 2;
	uint32 y = (screen_rectangle.bottom - screen_rectangle.top) / 2 - (window_rectangle.bottom - window_rectangle.top) / 2;

	if(!window_set_position(window, x, y)) return false;

	return true;
}




HWND
create_static(HINSTANCE instance_handle, const HWND parent, const wchar_t * text)
{
	Инициализировать_Если_Это_Ещё_Не_Сделано();

	HWND result = CreateWindow(L"STATIC", text, WS_CHILD, 0, 0, 0, 0, parent, nullptr, instance_handle, nullptr);

	if(!result){
		error_last();
		error("create_static() - error in CreateWindow()");
		return null;
	}

	return result;
}




HWND
create_button(HINSTANCE instance_handle, const HWND parent, const wchar_t * text, const uint16 id)
{
	Инициализировать_Если_Это_Ещё_Не_Сделано();

	HWND result = CreateWindow(L"BUTTON", text, WS_CHILD | BS_FLAT, 0, 0, 0, 0, parent, (HMENU)id, instance_handle, nullptr);

	if(!result)
	{
		error_last();
		error("create_button() - error in CreateWindow()");
		return null;
	}

	return result;
}




HWND
create_progress(HINSTANCE instance_handle, const HWND parent)
{
	Инициализировать_Если_Это_Ещё_Не_Сделано();

	HWND result = CreateWindow(PROGRESS_CLASS, L"", WS_CHILD, 0, 0, 0, 0, parent, nullptr, instance_handle, nullptr);

	if(!result){
		error_last();
		error("create_progress() - error in CreateWindow()");
		return null;
	}

	return result;
}




HWND
create_window(HINSTANCE instance_handle, const wchar_t * class_name, const wchar_t * text, uint32 style)
{
	Инициализировать_Если_Это_Ещё_Не_Сделано();

	HWND result = CreateWindow(class_name, text, style, 0, 0, 0, 0, nullptr, nullptr, instance_handle, nullptr);

	if(!result){
		error_last();
		error("create_window() - error in CreateWindow()");
		return null;
	}

	return result;
}




static
BOOL
CALLBACK
set_standard_font(HWND child, LPARAM lParam)
{
	if(Стандартный_Шрифт != null)
	{
		SendMessageW(child, WM_SETFONT, (WPARAM)Стандартный_Шрифт, TRUE);
	}

	return TRUE;
}




bool
window_set_standard_font(HWND window)
{
	Инициализировать_Если_Это_Ещё_Не_Сделано();

	if(!EnumChildWindows(window, set_standard_font, 0))
	{
		// There are no child windows
		if (GetLastError() == 0)
		{
			return true;
		}




		error_last();

		error("window_set_standard_font() - error in EnumChildWindows()");

		return false;
	}




	return true;
}




bool
window_show(HWND window, int show)
{
	ShowWindow(window, show);

	if(!UpdateWindow(window)){
		error_last();
		error("window_show() - error in UpdateWindow()");
		return false;
	}

	return true;
}




bool
window_close(HWND window)
{
	LRESULT result = SendMessageW(window, WM_CLOSE, 0, 0);
	if(!result) return true;
	return false;
}




bool
combo_box_clear(HWND combo_box)
{
	SendMessageW(combo_box, CB_RESETCONTENT, 0, 0);
	return true;
}




bool
combo_box_add(HWND combo_box, const wchar_t * string, const uint32 value)
{
	LRESULT index = SendMessageW(combo_box, CB_ADDSTRING, 0, (LPARAM)string);
	if(index == CB_ERR){
		error("combo_box_add() - error in SendMessageW(CB_ADDSTRING)");
		return false;
	}

	LRESULT result = SendMessageW(combo_box, CB_SETITEMDATA, (WPARAM)index, (LPARAM)value);
	if(result == CB_ERR){
		error("combo_box_add() - error in SendMessageW(CB_SETITEMDATA)");
		return false;
	}

	return true;
}




bool
combo_box_count(HWND combo_box, uint32 * count)
{
	LRESULT result = SendMessageW(combo_box, CB_GETCOUNT, 0, 0);
	if(result == CB_ERR){
		error("combo_box_count() - error in SendMessageW(CB_GETCOUNT)");
		return false;
	}

	*count = (uint32)result;
	return true;
}




static
bool
combo_box_get_value(HWND combo_box, const uint32 index, uint32 * value)
{
	LRESULT result = SendMessageW(combo_box, CB_GETITEMDATA, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_get_value() - error in SendMessageW(CB_GETITEMDATA)");
		return false;
	}

	*value = (uint32)result;
	return true;
}




bool
combo_box_get_current_value(HWND combo_box, uint32 * value)
{
	int32 index = combo_box_get_current_index(combo_box);
	if(index < 0) return false;

	if(!combo_box_get_value(combo_box, index, value)) { error("combo_box_get_current_value() - error in combo_box_get_value()"); return false; }

	return true;
}




bool
combo_box_set_current_value(HWND combo_box, const uint32 value){
	uint32 count;
	if(!combo_box_count(combo_box, &count)) { error("combo_box_set_current_value() - error in combo_box_count()"); return false; }

	for(uint32 index = 0; index < count; index++){
		uint32 current_value;
		if(!combo_box_get_value(combo_box, index, &current_value)) { error("combo_box_set_current_value() - error in combo_box_get_value()"); return false; }

		if(current_value == value){
			if(!combo_box_set_current_index(combo_box, index)) { error("combo_box_set_current_value() - error in combo_box_set_current_index()"); return false; }
			break;
		}
	}

	return true;
}




bool
combo_box_get_current_string(HWND combo_box, wchar_t * string, const uint string_buffer_length){
	int32 index = combo_box_get_current_index(combo_box);
	if(index < 0) return false;

	LRESULT result = SendMessageW(combo_box, CB_GETLBTEXTLEN, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_get_current_string() - error in SendMessageW(CB_GETLBTEXTLEN)");
		return false;
	}

	if(string_buffer_length < (uint)(result + 1)){
		error("combo_box_get_current_string() - string buffer is not enough");
		return false;
	}

	result = SendMessageW(combo_box, CB_GETLBTEXT, (WPARAM)index, (LPARAM)string);
	if(result == CB_ERR){
		error("combo_box_get_current_string() - error in SendMessageW(CB_GETLBTEXT)");
		return false;
	}

	string[string_buffer_length - 1] = 0;

	return true;
}




bool
combo_box_set_current_string(HWND combo_box, const wchar_t * string){
	LRESULT index = SendMessageW(combo_box, CB_FINDSTRINGEXACT, (WPARAM)(-1), (LPARAM)string);
	if(index == CB_ERR){
		error(L"combo_box_set_current_string() - error in SendMessageW(CB_FINDSTRINGEXACT) - can not find specified string. string = \"", string, L"\"");
		return false;
	}

	if(!combo_box_set_current_index(combo_box, (int32)index)) { error("combo_box_set_current_string() - error in combo_box_set_current_index()"); return false; }

	return true;
}




int32
combo_box_get_current_index(HWND combo_box){
	return (int32)SendMessageW(combo_box, CB_GETCURSEL, 0, 0);
}




bool
combo_box_set_current_index(HWND combo_box, const int32 index){
	LRESULT result = SendMessageW(combo_box, CB_SETCURSEL, (WPARAM)index, 0);
	if(result == CB_ERR){
		error("combo_box_set_current_index() - error in SendMessageW(CB_SETCURSEL)");
		return false;
	}

	return true;
}




bool
combo_box_remove_value(HWND combo_box, const uint32 value){
	uint32 count;
	if(!combo_box_count(combo_box, &count)) { error("combo_box_remove_value() - error in combo_box_count()"); return false; }

	for(uint32 index = 0; index < count; index++){
		uint32 current_value;
		if(!combo_box_get_value(combo_box, index, &current_value)) { error("combo_box_remove_value() - error in combo_box_get_value()"); return false; }

		if(current_value == value){
			LRESULT result = SendMessageW(combo_box, CB_DELETESTRING, (WPARAM)index, 0);
			if(result == CB_ERR){
				error("combo_box_remove_value() - error in SendMessageW(CB_DELETESTRING)");
				return false;
			}

			break;
		}
	}

	return true;
}




bool
list_box_clear(HWND list_box){
	SendMessageW(list_box, LB_RESETCONTENT, 0, 0);
	return true;
}




bool
list_box_add(HWND list_box, const wchar_t * string, const uint32 value){
	LRESULT index = SendMessageW(list_box, LB_ADDSTRING, 0, (LPARAM)string);
	if(index == LB_ERR || index == LB_ERRSPACE){
		error("list_box_add() - error in SendMessageW(LB_ADDSTRING)");
		return false;
	}

	LRESULT result = SendMessageW(list_box, LB_SETITEMDATA, (WPARAM)index, (LPARAM)value);
	if(result == LB_ERR){
		error("list_box_add() - error in SendMessageW(LB_SETITEMDATA)");
		return false;
	}

	return true;
}




bool
list_box_remove_index(HWND list_box, const uint32 index){
	LRESULT result = SendMessageW(list_box, LB_DELETESTRING, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_remove_index() - error in SendMessageW(LB_DELETESTRING)");
		return false;
	}

	return true;
}




int32
list_box_get_current_index(HWND list_box){
	return (int32)SendMessageW(list_box, LB_GETCURSEL, 0, 0);
}




bool
list_box_set_current_index(HWND list_box, const int32 index){
	LRESULT result = SendMessageW(list_box, LB_SETCURSEL, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_set_current_index() - error in SendMessageW(LB_SETCURSEL)");
		return false;
	}

	return true;
}




static
bool
list_box_get_value(HWND list_box, const uint32 index, uint32 * value){
	LRESULT result = SendMessageW(list_box, LB_GETITEMDATA, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_get_value() - error in SendMessageW(LB_GETITEMDATA)");
		return false;
	}

	*value = (uint32)result;
	return true;
}




bool
list_box_get_current_value(HWND list_box, uint32 * value){
	int32 index = list_box_get_current_index(list_box);
	if(index < 0) return false;

	if(!list_box_get_value(list_box, index, value)) { error("list_box_get_current_value() - error in list_box_get_value()"); return false; }

	return true;
}




bool
list_box_get_current_string(HWND list_box, wchar_t * string, const uint string_buffer_length){
	int32 index = list_box_get_current_index(list_box);
	if(index < 0) return false;

	LRESULT result = SendMessageW(list_box, LB_GETTEXTLEN, (WPARAM)index, 0);
	if(result == LB_ERR){
		error("list_box_get_current_string() - error in SendMessageW(LB_GETTEXTLEN)");
		return false;
	}

	if(string_buffer_length < (uint)(result + 1)){
		error("list_box_get_current_string() - string buffer is not enough");
		return false;
	}

	result = SendMessageW(list_box, LB_GETTEXT, (WPARAM)index, (LPARAM)string);
	if(result == LB_ERR){
		error("list_box_get_current_string() - error in SendMessageW(LB_GETTEXT)");
		return false;
	}

	string[string_buffer_length - 1] = 0;

	return true;
}




bool
list_box_count(HWND list_box, uint32 * count){
	LRESULT result = SendMessageW(list_box, LB_GETCOUNT, 0, 0);
	if(result == LB_ERR){
		error("list_box_count() - error in SendMessageW(LB_GETCOUNT)");
		return false;
	}

	*count = (uint32)result;
	return true;
}




bool
window_get_text(HWND window, wchar_t * buffer, const uint buffer_length){
	if(buffer_length == 0) return false;

	LRESULT result = SendMessageW(window, WM_GETTEXT, (WPARAM)buffer_length, (LPARAM)buffer);
	if(result < 0){
		error("window_get_text() - error in SendMessageW(WM_GETTEXT)");
		return false;
	}

	buffer[buffer_length - 1] = 0;

	return true;
}




bool
window_set_text(HWND window, const wchar_t * string)
{
	LRESULT result = SendMessageW(window, WM_SETTEXT, 0, (LPARAM)string);
	if(result == TRUE) return true;

	error("window_set_text() - error in SendMessageW(WM_SETTEXT)");
	return false;
}




proc
window_enable(HWND window, const bool state)
{
	EnableWindow(window, state);
}




proc
edit_set_text_limit(HWND edit, const uint32 limit)
{
	SendMessageW(edit, EM_SETLIMITTEXT, (WPARAM)limit, 0);
}




bool
dialog_item_set_text(HWND dialog, int id, const wchar_t * string)
{
	BOOL Результат = SetDlgItemTextW
	(
		dialog,		// [in] HWND   hDlg,
		id,			// [in] int    nIDDlgItem,
		string		// [in] LPCSTR lpString
	);

	if (Результат)
	{
		return true;
	}




	error("dialog_item_set_text() - error in SetDlgItemTextW()");

	return false;
}




proc
debug_window_message(uint64 WindowHandle, uint64 Message, uint64 wParam, uint64 lParam)
{
	const uint32 buffer_length = 500;
	char buffer[buffer_length];
	buffer[0] = 0;

	const uint32 WindowHandle0xBufferLength = 50;
	char WindowHandle0xBuffer[WindowHandle0xBufferLength];

	snprintf(WindowHandle0xBuffer, WindowHandle0xBufferLength, "0x%llX", WindowHandle);
	WindowHandle0xBuffer[WindowHandle0xBufferLength - 1] = 0;

	const uint32 Message0xBufferLength = 50;
	char Message0xBuffer[Message0xBufferLength];

	snprintf(Message0xBuffer, Message0xBufferLength, "0x%llX", Message);
	Message0xBuffer[Message0xBufferLength - 1] = 0;

	const uint32 wParam0xBufferLength = 50;
	char wParam0xBuffer[wParam0xBufferLength];

	snprintf(wParam0xBuffer, wParam0xBufferLength, "0x%llX", wParam);
	wParam0xBuffer[wParam0xBufferLength - 1] = 0;

	const uint32 lParam0xBufferLength = 50;
	char lParam0xBuffer[lParam0xBufferLength];

	snprintf(lParam0xBuffer, lParam0xBufferLength, "0x%llX", lParam);
	lParam0xBuffer[lParam0xBufferLength - 1] = 0;

	char_append(buffer, buffer_length, "Window Message: HWND = ");
	char_append(buffer, buffer_length, WindowHandle0xBuffer);

	if (Message != WM_GETTEXT) {
		const uint32 wchar_t_buffer_length = 200;
		wchar_t wchar_t_buffer[wchar_t_buffer_length];
		const uint32 char_buffer_length = 200;
		char char_buffer[char_buffer_length];

		if (window_get_text((HWND)WindowHandle, wchar_t_buffer, wchar_t_buffer_length)) {
			wchar_t_buffer[wchar_t_buffer_length - 1] = 0;
			convert_wchar_t_to_char(wchar_t_buffer, char_buffer, char_buffer_length);

			char_append(buffer, buffer_length, "; Window Text = ");
			char_append(buffer, buffer_length, char_buffer);
		}
	}

	const char * MessageText = null;

	const uint32 wParamBufferLength = 400;
	char wParamBuffer[wParamBufferLength];
	wParamBuffer[0] = 0;

	const uint32 lParamBufferLength = 400;
	char lParamBuffer[lParamBufferLength];
	lParamBuffer[0] = 0;

	switch (Message) {
		case WM_NULL: { MessageText = (const char *)"WM_NULL"; break; }
		case WM_CREATE: { MessageText = (const char *)"WM_CREATE"; break; }
		case WM_DESTROY: { MessageText = (const char *)"WM_DESTROY"; break; }
		case WM_MOVE: { MessageText = (const char *)"WM_MOVE"; break; }
		case WM_SIZE: { MessageText = (const char *)"WM_SIZE"; break; }
		case WM_ACTIVATE: { MessageText = (const char *)"WM_ACTIVATE"; break; }

		case WM_SETFOCUS: { MessageText = (const char *)"WM_SETFOCUS"; break; }
		case WM_KILLFOCUS: { MessageText = (const char *)"WM_KILLFOCUS"; break; }
		case WM_ENABLE: { MessageText = (const char *)"WM_ENABLE"; break; }
		case WM_SETREDRAW: { MessageText = (const char *)"WM_SETREDRAW"; break; }
		case WM_SETTEXT: { MessageText = (const char *)"WM_SETTEXT"; break; }
		case WM_GETTEXT: { MessageText = (const char *)"WM_GETTEXT"; break; }
		case WM_GETTEXTLENGTH: { MessageText = (const char *)"WM_GETTEXTLENGTH"; break; }
		case WM_PAINT: { MessageText = (const char *)"WM_PAINT"; break; }
		case WM_CLOSE: { MessageText = (const char *)"WM_CLOSE"; break; }

		case WM_QUERYENDSESSION: { MessageText = (const char *)"WM_QUERYENDSESSION"; break; }
		case WM_QUERYOPEN: { MessageText = (const char *)"WM_QUERYOPEN"; break; }
		case WM_ENDSESSION: { MessageText = (const char *)"WM_ENDSESSION"; break; }

		case WM_QUIT: { MessageText = (const char *)"WM_QUIT"; break; }
		case WM_ERASEBKGND: { MessageText = (const char *)"WM_ERASEBKGND"; break; }
		case WM_SYSCOLORCHANGE: { MessageText = (const char *)"WM_SYSCOLORCHANGE"; break; }
		case WM_SHOWWINDOW: { MessageText = (const char *)"WM_SHOWWINDOW"; break; }
		case WM_WININICHANGE: { MessageText = (const char *)"WM_WININICHANGE"; break; }

		case WM_DEVMODECHANGE: { MessageText = (const char *)"WM_DEVMODECHANGE"; break; }

		case WM_ACTIVATEAPP:
		{
			MessageText = (const char *)"WM_ACTIVATEAPP";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Window is being activated");
				char_append(lParamBuffer, lParamBufferLength, "Id of the thread that owns the window being DEactivated = ");
				char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Window is being DEactivated");
				char_append(lParamBuffer, lParamBufferLength, "Id of the thread that owns the window being activated = ");
				char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);
			}

			break;
		}

		case WM_FONTCHANGE: { MessageText = (const char *)"WM_FONTCHANGE"; break; }
		case WM_TIMECHANGE: { MessageText = (const char *)"WM_TIMECHANGE"; break; }
		case WM_CANCELMODE: { MessageText = (const char *)"WM_CANCELMODE"; break; }
		case WM_SETCURSOR: { MessageText = (const char *)"WM_SETCURSOR"; break; }
		case WM_MOUSEACTIVATE: { MessageText = (const char *)"WM_MOUSEACTIVATE"; break; }
		case WM_CHILDACTIVATE: { MessageText = (const char *)"WM_CHILDACTIVATE"; break; }
		case WM_QUEUESYNC: { MessageText = (const char *)"WM_QUEUESYNC"; break; }
		case WM_GETMINMAXINFO: { MessageText = (const char *)"WM_GETMINMAXINFO"; break; }

		case WM_PAINTICON: { MessageText = (const char *)"WM_PAINTICON"; break; }
		case WM_ICONERASEBKGND: { MessageText = (const char *)"WM_ICONERASEBKGND"; break; }
		case WM_NEXTDLGCTL: { MessageText = (const char *)"WM_NEXTDLGCTL"; break; }
		case WM_SPOOLERSTATUS: { MessageText = (const char *)"WM_SPOOLERSTATUS"; break; }
		case WM_DRAWITEM: { MessageText = (const char *)"WM_DRAWITEM"; break; }
		case WM_MEASUREITEM: { MessageText = (const char *)"WM_MEASUREITEM"; break; }
		case WM_DELETEITEM: { MessageText = (const char *)"WM_DELETEITEM"; break; }
		case WM_VKEYTOITEM: { MessageText = (const char *)"WM_VKEYTOITEM"; break; }
		case WM_CHARTOITEM: { MessageText = (const char *)"WM_CHARTOITEM"; break; }
		case WM_SETFONT: { MessageText = (const char *)"WM_SETFONT"; break; }
		case WM_GETFONT: { MessageText = (const char *)"WM_GETFONT"; break; }
		case WM_SETHOTKEY: { MessageText = (const char *)"WM_SETHOTKEY"; break; }
		case WM_GETHOTKEY: { MessageText = (const char *)"WM_GETHOTKEY"; break; }
		case WM_QUERYDRAGICON: { MessageText = (const char *)"WM_QUERYDRAGICON"; break; }
		case WM_COMPAREITEM: { MessageText = (const char *)"WM_COMPAREITEM"; break; }

		case WM_GETOBJECT: { MessageText = (const char *)"WM_GETOBJECT"; break; }

		case WM_COMPACTING: { MessageText = (const char *)"WM_COMPACTING"; break; }
		case WM_COMMNOTIFY: { MessageText = (const char *)"WM_COMMNOTIFY"; break; }
		case WM_WINDOWPOSCHANGING: { MessageText = (const char *)"WM_WINDOWPOSCHANGING"; break; }
		case WM_WINDOWPOSCHANGED: { MessageText = (const char *)"WM_WINDOWPOSCHANGED"; break; }

		case WM_POWER: { MessageText = (const char *)"WM_POWER"; break; }

		case WM_COPYDATA: { MessageText = (const char *)"WM_COPYDATA"; break; }
		case WM_CANCELJOURNAL: { MessageText = (const char *)"WM_CANCELJOURNAL"; break; }

		case WM_NOTIFY: { MessageText = (const char *)"WM_NOTIFY"; break; }
		case WM_INPUTLANGCHANGEREQUEST: { MessageText = (const char *)"WM_INPUTLANGCHANGEREQUEST"; break; }
		case WM_INPUTLANGCHANGE: { MessageText = (const char *)"WM_INPUTLANGCHANGE"; break; }
		case WM_TCARD: { MessageText = (const char *)"WM_TCARD"; break; }
		case WM_HELP: { MessageText = (const char *)"WM_HELP"; break; }
		case WM_USERCHANGED: { MessageText = (const char *)"WM_USERCHANGED"; break; }
		case WM_NOTIFYFORMAT: { MessageText = (const char *)"WM_NOTIFYFORMAT"; break; }

		case WM_CONTEXTMENU: { MessageText = (const char *)"WM_CONTEXTMENU"; break; }
		case WM_STYLECHANGING: { MessageText = (const char *)"WM_STYLECHANGING"; break; }
		case WM_STYLECHANGED: { MessageText = (const char *)"WM_STYLECHANGED"; break; }
		case WM_DISPLAYCHANGE: { MessageText = (const char *)"WM_DISPLAYCHANGE"; break; }
		case WM_GETICON: { MessageText = (const char *)"WM_GETICON"; break; }
		case WM_SETICON: { MessageText = (const char *)"WM_SETICON"; break; }

		case WM_NCCREATE: { MessageText = (const char *)"WM_NCCREATE"; break; }
		case WM_NCDESTROY: { MessageText = (const char *)"WM_NCDESTROY"; break; }
		case WM_NCCALCSIZE: { MessageText = (const char *)"WM_NCCALCSIZE"; break; }
		case WM_NCHITTEST: { MessageText = (const char *)"WM_NCHITTEST"; break; }
		case WM_NCPAINT: { MessageText = (const char *)"WM_NCPAINT"; break; }
		case WM_NCACTIVATE: { MessageText = (const char *)"WM_NCACTIVATE"; break; }
		case WM_GETDLGCODE: { MessageText = (const char *)"WM_GETDLGCODE"; break; }

		case WM_SYNCPAINT: { MessageText = (const char *)"WM_SYNCPAINT"; break; }

		case WM_NCMOUSEMOVE: { MessageText = (const char *)"WM_NCMOUSEMOVE"; break; }
		case WM_NCLBUTTONDOWN: { MessageText = (const char *)"WM_NCLBUTTONDOWN"; break; }
		case WM_NCLBUTTONUP: { MessageText = (const char *)"WM_NCLBUTTONUP"; break; }
		case WM_NCLBUTTONDBLCLK: { MessageText = (const char *)"WM_NCLBUTTONDBLCLK"; break; }
		case WM_NCRBUTTONDOWN: { MessageText = (const char *)"WM_NCRBUTTONDOWN"; break; }
		case WM_NCRBUTTONUP: { MessageText = (const char *)"WM_NCRBUTTONUP"; break; }
		case WM_NCRBUTTONDBLCLK: { MessageText = (const char *)"WM_NCRBUTTONDBLCLK"; break; }
		case WM_NCMBUTTONDOWN: { MessageText = (const char *)"WM_NCMBUTTONDOWN"; break; }
		case WM_NCMBUTTONUP: { MessageText = (const char *)"WM_NCMBUTTONUP"; break; }
		case WM_NCMBUTTONDBLCLK: { MessageText = (const char *)"WM_NCMBUTTONDBLCLK"; break; }

		case WM_NCXBUTTONDOWN: { MessageText = (const char *)"WM_NCXBUTTONDOWN"; break; }
		case WM_NCXBUTTONUP: { MessageText = (const char *)"WM_NCXBUTTONUP"; break; }
		case WM_NCXBUTTONDBLCLK: { MessageText = (const char *)"WM_NCXBUTTONDBLCLK"; break; }

		case WM_INPUT_DEVICE_CHANGE: { MessageText = (const char *)"WM_INPUT_DEVICE_CHANGE"; break; }

		case WM_INPUT: { MessageText = (const char *)"WM_INPUT"; break; }

		case WM_KEYDOWN: { MessageText = (const char *)"WM_KEYDOWN"; break; }
		case WM_KEYUP: { MessageText = (const char *)"WM_KEYUP"; break; }
		case WM_CHAR: { MessageText = (const char *)"WM_CHAR"; break; }
		case WM_DEADCHAR: { MessageText = (const char *)"WM_DEADCHAR"; break; }
		case WM_SYSKEYDOWN: { MessageText = (const char *)"WM_SYSKEYDOWN"; break; }
		case WM_SYSKEYUP: { MessageText = (const char *)"WM_SYSKEYUP"; break; }
		case WM_SYSCHAR: { MessageText = (const char *)"WM_SYSCHAR"; break; }
		case WM_SYSDEADCHAR: { MessageText = (const char *)"WM_SYSDEADCHAR"; break; }
		case WM_UNICHAR: { MessageText = (const char *)"WM_UNICHAR"; break; }
		case UNICODE_NOCHAR: { MessageText = (const char *)"UNICODE_NOCHAR"; break; }

		case WM_IME_STARTCOMPOSITION: { MessageText = (const char *)"WM_IME_STARTCOMPOSITION"; break; }
		case WM_IME_ENDCOMPOSITION: { MessageText = (const char *)"WM_IME_ENDCOMPOSITION"; break; }

		case WM_IME_COMPOSITION:
		{
			MessageText = (const char *)"WM_IME_COMPOSITION";

			if (lParam & GCS_COMPATTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPATTR, ");
			}
			if (lParam & GCS_COMPCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPCLAUSE, ");
			}
			if (lParam & GCS_COMPREADSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADSTR, ");
			}
			if (lParam & GCS_COMPREADATTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADATTR, ");
			}
			if (lParam & GCS_COMPREADCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPREADCLAUSE, ");
			}
			if (lParam & GCS_COMPSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_COMPSTR, ");
			}
			if (lParam & GCS_CURSORPOS) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_CURSORPOS, ");
			}
			if (lParam & GCS_DELTASTART) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_DELTASTART, ");
			}
			if (lParam & GCS_RESULTCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTCLAUSE, ");
			}
			if (lParam & GCS_RESULTREADCLAUSE) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTREADCLAUSE, ");
			}
			if (lParam & GCS_RESULTREADSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTREADSTR, ");
			}
			if (lParam & GCS_RESULTSTR) {
				char_append(lParamBuffer, lParamBufferLength, "GCS_RESULTSTR, ");
			}

			if (lParam & CS_INSERTCHAR) {
				char_append(lParamBuffer, lParamBufferLength, "CS_INSERTCHAR, ");
			}
			if (lParam & CS_NOMOVECARET) {
				char_append(lParamBuffer, lParamBufferLength, "CS_NOMOVECARET, ");
			}

			break;
		}

		case WM_INITDIALOG: { MessageText = (const char *)"WM_INITDIALOG"; break; }
		case WM_COMMAND: { MessageText = (const char *)"WM_COMMAND"; break; }
		case WM_SYSCOMMAND: { MessageText = (const char *)"WM_SYSCOMMAND"; break; }
		case WM_TIMER: { MessageText = (const char *)"WM_TIMER"; break; }
		case WM_HSCROLL: { MessageText = (const char *)"WM_HSCROLL"; break; }
		case WM_VSCROLL: { MessageText = (const char *)"WM_VSCROLL"; break; }
		case WM_INITMENU: { MessageText = (const char *)"WM_INITMENU"; break; }
		case WM_INITMENUPOPUP: { MessageText = (const char *)"WM_INITMENUPOPUP"; break; }

		case WM_MENUSELECT: { MessageText = (const char *)"WM_MENUSELECT"; break; }
		case WM_MENUCHAR: { MessageText = (const char *)"WM_MENUCHAR"; break; }
		case WM_ENTERIDLE: { MessageText = (const char *)"WM_ENTERIDLE"; break; }

		case WM_MENURBUTTONUP: { MessageText = (const char *)"WM_MENURBUTTONUP"; break; }
		case WM_MENUDRAG: { MessageText = (const char *)"WM_MENUDRAG"; break; }
		case WM_MENUGETOBJECT: { MessageText = (const char *)"WM_MENUGETOBJECT"; break; }
		case WM_UNINITMENUPOPUP: { MessageText = (const char *)"WM_UNINITMENUPOPUP"; break; }
		case WM_MENUCOMMAND: { MessageText = (const char *)"WM_MENUCOMMAND"; break; }

		case WM_CHANGEUISTATE: { MessageText = (const char *)"WM_CHANGEUISTATE"; break; }
		case WM_UPDATEUISTATE: { MessageText = (const char *)"WM_UPDATEUISTATE"; break; }
		case WM_QUERYUISTATE: { MessageText = (const char *)"WM_QUERYUISTATE"; break; }

		case WM_CTLCOLORMSGBOX: { MessageText = (const char *)"WM_CTLCOLORMSGBOX"; break; }
		case WM_CTLCOLOREDIT: { MessageText = (const char *)"WM_CTLCOLOREDIT"; break; }
		case WM_CTLCOLORLISTBOX: { MessageText = (const char *)"WM_CTLCOLORLISTBOX"; break; }
		case WM_CTLCOLORBTN: { MessageText = (const char *)"WM_CTLCOLORBTN"; break; }
		case WM_CTLCOLORDLG: { MessageText = (const char *)"WM_CTLCOLORDLG"; break; }
		case WM_CTLCOLORSCROLLBAR: { MessageText = (const char *)"WM_CTLCOLORSCROLLBAR"; break; }
		case WM_CTLCOLORSTATIC: { MessageText = (const char *)"WM_CTLCOLORSTATIC"; break; }

		case WM_MOUSEMOVE: { MessageText = (const char *)"WM_MOUSEMOVE"; break; }
		case WM_LBUTTONDOWN: { MessageText = (const char *)"WM_LBUTTONDOWN"; break; }
		case WM_LBUTTONUP: { MessageText = (const char *)"WM_LBUTTONUP"; break; }
		case WM_LBUTTONDBLCLK: { MessageText = (const char *)"WM_LBUTTONDBLCLK"; break; }
		case WM_RBUTTONDOWN: { MessageText = (const char *)"WM_RBUTTONDOWN"; break; }
		case WM_RBUTTONUP: { MessageText = (const char *)"WM_RBUTTONUP"; break; }
		case WM_RBUTTONDBLCLK: { MessageText = (const char *)"WM_RBUTTONDBLCLK"; break; }
		case WM_MBUTTONDOWN: { MessageText = (const char *)"WM_MBUTTONDOWN"; break; }
		case WM_MBUTTONUP: { MessageText = (const char *)"WM_MBUTTONUP"; break; }
		case WM_MBUTTONDBLCLK: { MessageText = (const char *)"WM_MBUTTONDBLCLK"; break; }
		case WM_MOUSEWHEEL: { MessageText = (const char *)"WM_MOUSEWHEEL"; break; }
		case WM_XBUTTONDOWN: { MessageText = (const char *)"WM_XBUTTONDOWN"; break; }
		case WM_XBUTTONUP: { MessageText = (const char *)"WM_XBUTTONUP"; break; }
		case WM_XBUTTONDBLCLK: { MessageText = (const char *)"WM_XBUTTONDBLCLK"; break; }

		case WM_PARENTNOTIFY: { MessageText = (const char *)"WM_PARENTNOTIFY"; break; }
		case WM_ENTERMENULOOP: { MessageText = (const char *)"WM_ENTERMENULOOP"; break; }
		case WM_EXITMENULOOP: { MessageText = (const char *)"WM_EXITMENULOOP"; break; }
		case WM_NEXTMENU: { MessageText = (const char *)"WM_NEXTMENU"; break; }
		case WM_SIZING: { MessageText = (const char *)"WM_SIZING"; break; }
		case WM_CAPTURECHANGED: { MessageText = (const char *)"WM_CAPTURECHANGED"; break; }
		case WM_MOVING: { MessageText = (const char *)"WM_MOVING"; break; }

		case WM_POWERBROADCAST: { MessageText = (const char *)"WM_POWERBROADCAST"; break; }

		case WM_DEVICECHANGE: { MessageText = (const char *)"WM_DEVICECHANGE"; break; }

		case WM_MDICREATE: { MessageText = (const char *)"WM_MDICREATE"; break; }
		case WM_MDIDESTROY: { MessageText = (const char *)"WM_MDIDESTROY"; break; }
		case WM_MDIACTIVATE: { MessageText = (const char *)"WM_MDIACTIVATE"; break; }
		case WM_MDIRESTORE: { MessageText = (const char *)"WM_MDIRESTORE"; break; }
		case WM_MDINEXT: { MessageText = (const char *)"WM_MDINEXT"; break; }
		case WM_MDIMAXIMIZE: { MessageText = (const char *)"WM_MDIMAXIMIZE"; break; }
		case WM_MDITILE: { MessageText = (const char *)"WM_MDITILE"; break; }
		case WM_MDICASCADE: { MessageText = (const char *)"WM_MDICASCADE"; break; }
		case WM_MDIICONARRANGE: { MessageText = (const char *)"WM_MDIICONARRANGE"; break; }
		case WM_MDIGETACTIVE: { MessageText = (const char *)"WM_MDIGETACTIVE"; break; }

		case WM_MDISETMENU: { MessageText = (const char *)"WM_MDISETMENU"; break; }
		case WM_ENTERSIZEMOVE: { MessageText = (const char *)"WM_ENTERSIZEMOVE"; break; }
		case WM_EXITSIZEMOVE: { MessageText = (const char *)"WM_EXITSIZEMOVE"; break; }
		case WM_DROPFILES: { MessageText = (const char *)"WM_DROPFILES"; break; }
		case WM_MDIREFRESHMENU: { MessageText = (const char *)"WM_MDIREFRESHMENU"; break; }

		case WM_IME_SETCONTEXT:
		{
			MessageText = (const char *)"WM_IME_SETCONTEXT";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Window is active");
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Window is INactive");
			}

			break;
		}

		case WM_IME_NOTIFY:
		{
			MessageText = (const char *)"WM_IME_NOTIFY";

			switch (wParam) {
				case IMN_CHANGECANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_CHANGECANDIDATE"); break; }
				case IMN_CLOSECANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_CLOSECANDIDATE"); break; }
				case IMN_CLOSESTATUSWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_CLOSESTATUSWINDOW"); break; }
				case IMN_GUIDELINE: { char_append(wParamBuffer, wParamBufferLength, "IMN_GUIDELINE"); break; }
				case IMN_OPENCANDIDATE: { char_append(wParamBuffer, wParamBufferLength, "IMN_OPENCANDIDATE"); break; }
				case IMN_OPENSTATUSWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_OPENSTATUSWINDOW"); break; }
				case IMN_SETCANDIDATEPOS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCANDIDATEPOS"); break; }
				case IMN_SETCOMPOSITIONFONT: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCOMPOSITIONFONT"); break; }
				case IMN_SETCOMPOSITIONWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCOMPOSITIONWINDOW"); break; }
				case IMN_SETCONVERSIONMODE: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETCONVERSIONMODE"); break; }
				case IMN_SETOPENSTATUS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETOPENSTATUS"); break; }
				case IMN_SETSENTENCEMODE: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETSENTENCEMODE"); break; }
				case IMN_SETSTATUSWINDOWPOS: { char_append(wParamBuffer, wParamBufferLength, "IMN_SETSTATUSWINDOWPOS"); break; }
			}

			break;
		}

		case WM_IME_CONTROL: { MessageText = (const char *)"WM_IME_CONTROL"; break; }
		case WM_IME_COMPOSITIONFULL: { MessageText = (const char *)"WM_IME_COMPOSITIONFULL"; break; }

		case WM_IME_SELECT:
		{
			MessageText = (const char *)"WM_IME_SELECT";

			if (wParam) {
				char_append(wParamBuffer, wParamBufferLength, "Specified IME is selected");
			}
			else {
				char_append(wParamBuffer, wParamBufferLength, "Specified IME is no longer selected");
			}

			char_append(lParamBuffer, lParamBufferLength, "Input locale identifier = ");
			char_append(lParamBuffer, lParamBufferLength, lParam0xBuffer);

			if ((lParam & 0xFFFF) == 0x0409) {
				char_append(lParamBuffer, lParamBufferLength, " (English US)");
			}
			else if ((lParam & 0xFFFF) == 0x0419) {
				char_append(lParamBuffer, lParamBufferLength, " (Russian RU)");
			}
			else if ((lParam & 0xFFFF) == 0x0422) {
				char_append(lParamBuffer, lParamBufferLength, " (Ukrainian UA)");
			}

			break;
		}

		case WM_IME_CHAR: { MessageText = (const char *)"WM_IME_CHAR"; break; }

		case WM_IME_REQUEST:
		{
			MessageText = (const char *)"WM_IME_REQUEST";

			switch (wParam) {
				case IMR_CANDIDATEWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMR_CANDIDATEWINDOW"); break; }
				case IMR_COMPOSITIONFONT: { char_append(wParamBuffer, wParamBufferLength, "IMR_COMPOSITIONFONT"); break; }
				case IMR_COMPOSITIONWINDOW: { char_append(wParamBuffer, wParamBufferLength, "IMR_COMPOSITIONWINDOW"); break; }
				case IMR_CONFIRMRECONVERTSTRING: { char_append(wParamBuffer, wParamBufferLength, "IMR_CONFIRMRECONVERTSTRING"); break; }
				case IMR_DOCUMENTFEED: { char_append(wParamBuffer, wParamBufferLength, "IMR_DOCUMENTFEED"); break; }
				case IMR_QUERYCHARPOSITION: { char_append(wParamBuffer, wParamBufferLength, "IMR_QUERYCHARPOSITION"); break; }
				case IMR_RECONVERTSTRING: { char_append(wParamBuffer, wParamBufferLength, "IMR_RECONVERTSTRING"); break; }
			}

			break;
		}

		case WM_IME_KEYDOWN: { MessageText = (const char *)"WM_IME_KEYDOWN"; break; }
		case WM_IME_KEYUP: { MessageText = (const char *)"WM_IME_KEYUP"; break; }

		case WM_MOUSEHOVER: { MessageText = (const char *)"WM_MOUSEHOVER"; break; }
		case WM_MOUSELEAVE: { MessageText = (const char *)"WM_MOUSELEAVE"; break; }
		case WM_NCMOUSEHOVER: { MessageText = (const char *)"WM_NCMOUSEHOVER"; break; }
		case WM_NCMOUSELEAVE: { MessageText = (const char *)"WM_NCMOUSELEAVE"; break; }
		case WM_WTSSESSION_CHANGE: { MessageText = (const char *)"WM_WTSSESSION_CHANGE"; break; }

		case WM_TABLET_FIRST: { MessageText = (const char *)"WM_TABLET_FIRST"; break; }
		case WM_TABLET_LAST: { MessageText = (const char *)"WM_TABLET_LAST"; break; }

		case WM_CUT: { MessageText = (const char *)"WM_CUT"; break; }
		case WM_COPY: { MessageText = (const char *)"WM_COPY"; break; }
		case WM_PASTE: { MessageText = (const char *)"WM_PASTE"; break; }
		case WM_CLEAR: { MessageText = (const char *)"WM_CLEAR"; break; }
		case WM_UNDO: { MessageText = (const char *)"WM_UNDO"; break; }
		case WM_RENDERFORMAT: { MessageText = (const char *)"WM_RENDERFORMAT"; break; }
		case WM_RENDERALLFORMATS: { MessageText = (const char *)"WM_RENDERALLFORMATS"; break; }
		case WM_DESTROYCLIPBOARD: { MessageText = (const char *)"WM_DESTROYCLIPBOARD"; break; }
		case WM_DRAWCLIPBOARD: { MessageText = (const char *)"WM_DRAWCLIPBOARD"; break; }
		case WM_PAINTCLIPBOARD: { MessageText = (const char *)"WM_PAINTCLIPBOARD"; break; }
		case WM_VSCROLLCLIPBOARD: { MessageText = (const char *)"WM_VSCROLLCLIPBOARD"; break; }
		case WM_SIZECLIPBOARD: { MessageText = (const char *)"WM_SIZECLIPBOARD"; break; }
		case WM_ASKCBFORMATNAME: { MessageText = (const char *)"WM_ASKCBFORMATNAME"; break; }
		case WM_CHANGECBCHAIN: { MessageText = (const char *)"WM_CHANGECBCHAIN"; break; }
		case WM_HSCROLLCLIPBOARD: { MessageText = (const char *)"WM_HSCROLLCLIPBOARD"; break; }
		case WM_QUERYNEWPALETTE: { MessageText = (const char *)"WM_QUERYNEWPALETTE"; break; }
		case WM_PALETTEISCHANGING: { MessageText = (const char *)"WM_PALETTEISCHANGING"; break; }
		case WM_PALETTECHANGED: { MessageText = (const char *)"WM_PALETTECHANGED"; break; }
		case WM_HOTKEY: { MessageText = (const char *)"WM_HOTKEY"; break; }

		case WM_PRINT: { MessageText = (const char *)"WM_PRINT"; break; }
		case WM_PRINTCLIENT: { MessageText = (const char *)"WM_PRINTCLIENT"; break; }

		case WM_APPCOMMAND: { MessageText = (const char *)"WM_APPCOMMAND"; break; }

		case WM_THEMECHANGED: { MessageText = (const char *)"WM_THEMECHANGED"; break; }

		case WM_CLIPBOARDUPDATE: { MessageText = (const char *)"WM_CLIPBOARDUPDATE"; break; }

		case EM_GETSEL: { MessageText = (const char *)"EM_GETSEL"; break; }
		case EM_SETSEL: { MessageText = (const char *)"EM_SETSEL"; break; }
		case EM_GETRECT: { MessageText = (const char *)"EM_GETRECT"; break; }
		case EM_SETRECT: { MessageText = (const char *)"EM_SETRECT"; break; }
		case EM_SETRECTNP: { MessageText = (const char *)"EM_SETRECTNP"; break; }
		case EM_SCROLL: { MessageText = (const char *)"EM_SCROLL"; break; }
		case EM_LINESCROLL: { MessageText = (const char *)"EM_LINESCROLL"; break; }
		case EM_SCROLLCARET: { MessageText = (const char *)"EM_SCROLLCARET"; break; }
		case EM_GETMODIFY: { MessageText = (const char *)"EM_GETMODIFY"; break; }
		case EM_SETMODIFY: { MessageText = (const char *)"EM_SETMODIFY"; break; }
		case EM_GETLINECOUNT: { MessageText = (const char *)"EM_GETLINECOUNT"; break; }
		case EM_LINEINDEX: { MessageText = (const char *)"EM_LINEINDEX"; break; }
		case EM_SETHANDLE: { MessageText = (const char *)"EM_SETHANDLE"; break; }
		case EM_GETHANDLE: { MessageText = (const char *)"EM_GETHANDLE"; break; }
		case EM_GETTHUMB: { MessageText = (const char *)"EM_GETTHUMB"; break; }
		case EM_LINELENGTH: { MessageText = (const char *)"EM_LINELENGTH"; break; }
		case EM_REPLACESEL: { MessageText = (const char *)"EM_REPLACESEL"; break; }
		case EM_GETLINE: { MessageText = (const char *)"EM_GETLINE"; break; }
		case EM_CANUNDO: { MessageText = (const char *)"EM_CANUNDO"; break; }
		case EM_UNDO: { MessageText = (const char *)"EM_UNDO"; break; }
		case EM_FMTLINES: { MessageText = (const char *)"EM_FMTLINES"; break; }
		case EM_LINEFROMCHAR: { MessageText = (const char *)"EM_LINEFROMCHAR"; break; }
		case EM_SETTABSTOPS: { MessageText = (const char *)"EM_SETTABSTOPS"; break; }
		case EM_SETPASSWORDCHAR: { MessageText = (const char *)"EM_SETPASSWORDCHAR"; break; }
		case EM_EMPTYUNDOBUFFER: { MessageText = (const char *)"EM_EMPTYUNDOBUFFER"; break; }
		case EM_GETFIRSTVISIBLELINE: { MessageText = (const char *)"EM_GETFIRSTVISIBLELINE"; break; }
		case EM_SETREADONLY: { MessageText = (const char *)"EM_SETREADONLY"; break; }
		case EM_SETWORDBREAKPROC: { MessageText = (const char *)"EM_SETWORDBREAKPROC"; break; }
		case EM_GETWORDBREAKPROC: { MessageText = (const char *)"EM_GETWORDBREAKPROC"; break; }
		case EM_GETPASSWORDCHAR: { MessageText = (const char *)"EM_GETPASSWORDCHAR"; break; }
		case EM_SETMARGINS: { MessageText = (const char *)"EM_SETMARGINS"; break; }
		case EM_GETMARGINS: { MessageText = (const char *)"EM_GETMARGINS"; break; }
		case EM_SETLIMITTEXT: { MessageText = (const char *)"EM_SETLIMITTEXT"; break; }
		case EM_GETLIMITTEXT: { MessageText = (const char *)"EM_GETLIMITTEXT"; break; }
		case EM_POSFROMCHAR: { MessageText = (const char *)"EM_POSFROMCHAR"; break; }
		case EM_CHARFROMPOS: { MessageText = (const char *)"EM_CHARFROMPOS"; break; }
		case EM_SETIMESTATUS: { MessageText = (const char *)"EM_SETIMESTATUS"; break; }
		case EM_GETIMESTATUS: { MessageText = (const char *)"EM_GETIMESTATUS"; break; }
	}

	char_append(buffer, buffer_length, "; Message = ");

	if (MessageText) {
		char_append(buffer, buffer_length, MessageText);
	}
	else {
		char_append(buffer, buffer_length, Message0xBuffer);
	}

	char_append(buffer, buffer_length, "; wParam = ");

	if (strlen(wParamBuffer)) {
		char_append(buffer, buffer_length, wParamBuffer);
	}
	else {
		char_append(buffer, buffer_length, wParam0xBuffer);
	}

	char_append(buffer, buffer_length, "; lParam = ");

	if (strlen(lParamBuffer)) {
		char_append(buffer, buffer_length, lParamBuffer);
	}
	else {
		char_append(buffer, buffer_length, lParam0xBuffer);
	}

	error(buffer);
}

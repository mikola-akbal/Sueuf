#pragma once

#include "framework.h"
#include "generic.h"




#define padding (8)




bool window_set_position(HWND window, const uint32 x, const uint32 y);
bool window_set_size(HWND window, const uint32 width, const uint32 height);
bool window_set_position_and_size(HWND window, const uint32 x, const uint32 y, const uint32 width, const uint32 height);
bool window_screen_center(HWND window);

HWND create_window(HINSTANCE instance_handle, const wchar_t * class_name, const wchar_t * text, uint32 style);
HWND create_static(HINSTANCE instance_handle, const HWND parent, const wchar_t * text);
HWND create_button(HINSTANCE instance_handle, const HWND parent, const wchar_t * text, const uint16 id);
HWND create_progress(HINSTANCE instance_handle, const HWND parent);

bool get_screen_rectangle(RECT * rectangle);
bool get_client_rectangle(const HWND window, RECT * rectangle);
bool get_window_rectangle(const HWND window, RECT * rectangle);
bool get_window_normal_placement(const HWND window, RECT * rectangle);

bool window_set_standard_font(HWND window);
bool window_show(HWND window, int show);

bool window_close(HWND window);

bool combo_box_clear(HWND combo_box);
bool combo_box_add(HWND combo_box, const wchar_t * string, const uint32 value);
bool combo_box_count(HWND combo_box, uint32 * count);
bool combo_box_get_current_value(HWND combo_box, uint32 * value);
bool combo_box_set_current_value(HWND combo_box, const uint32 value);
bool combo_box_get_current_string(HWND combo_box, wchar_t * string, const uint string_buffer_length);
bool combo_box_set_current_string(HWND combo_box, const wchar_t * string);
/* (-1) if no item selected */
int32 combo_box_get_current_index(HWND combo_box);
bool combo_box_set_current_index(HWND combo_box, const int32 index);
bool combo_box_remove_value(HWND combo_box, const uint32 value);

bool list_box_clear(HWND list_box);
bool list_box_add(HWND list_box, const wchar_t * string, const uint32 value);
bool list_box_remove_index(HWND list_box, const uint32 index);
bool list_box_get_current_value(HWND list_box, uint32 * value);
bool list_box_get_current_string(HWND list_box, wchar_t * string, const uint string_buffer_length);
bool list_box_count(HWND list_box, uint32 * count);
/* (-1) if no item selected */
int32 list_box_get_current_index(HWND list_box);
bool list_box_set_current_index(HWND list_box, const int32 index);

/* String is null-terminated */
bool window_get_text(HWND window, wchar_t * buffer, const uint buffer_length);
bool window_set_text(HWND window, const wchar_t * string);

proc window_enable(HWND window, const bool state);

proc edit_set_text_limit(HWND edit, const uint32 limit);

bool dialog_item_set_text(HWND dialog, int id, const wchar_t * string);

proc debug_window_message(uint64 WindowHandle, uint64 Message, uint64 wParam, uint64 lParam);

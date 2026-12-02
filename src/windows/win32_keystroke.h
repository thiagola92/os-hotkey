#ifndef WIN32KEYSTROKE_H
#define WIN32KEYSTROKE_H

#include <windows.h>
#include <godot_cpp/classes/input_event_key.hpp>

using namespace godot;

Error start_listen_win32();

void stop_listen_win32();

InputEvent *get_win32_event();

LRESULT CALLBACK _on_event(int number_code, WPARAM wParam, LPARAM lParam);

Key _get_godot_keycode(DWORD vkcode);

#endif

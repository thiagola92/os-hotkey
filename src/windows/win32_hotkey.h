#ifndef WIN32HOTKEY_H
#define WIN32HOTKEY_H

#include "../os_hotkey.h"

#include <windows.h>

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event_key.hpp>

using namespace godot;

void win32_enter_tree();
void win32_exit_tree();
void win32_process(OSHotkey* os_hotkey);
LRESULT CALLBACK _on_event(int number_code, WPARAM wParam, LPARAM lParam);
Key _get_godot_keycode(DWORD vkcode);

#endif

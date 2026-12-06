#include "win32_hotkey.h"
#include "godot_cpp/core/memory.hpp"
#include "win32_keymap.h"

HHOOK handle_hook;

static std::list<InputEventKey *> events;

void win32_enter_tree() {
    if (handle_hook) {
		WARN_PRINT_ONCE("Ignoring multiple OSHotkey per scene");
		return;
	}

	handle_hook = SetWindowsHookEx(WH_KEYBOARD_LL, _on_event, GetModuleHandle(NULL), 0);

	if (!handle_hook) {
		WARN_PRINT_ONCE("OSHotkey failed to set win32 hook");
		return;
	}
}

void win32_exit_tree() {
	if (handle_hook) {
		UnhookWindowsHookEx(handle_hook);
		handle_hook = nullptr;
	}
}

void win32_process(OSHotkey *os_hotkey) {
    if (!handle_hook) {
        return;
	}

	MSG msg;

	// Don't use GetMessage() because it will block until message arrive.
	PeekMessage(&msg, NULL, 0, 0, PM_REMOVE);

	if (events.size() > 0) {
		InputEventKey *event_key = events.front();
		events.pop_front();

		if (os_hotkey->has(event_key)) {
		    os_hotkey->emit_signal("activated", event_key);
		} else {
		    memdelete(event_key);
		}
	}
}

LRESULT CALLBACK _on_event(int number_code, WPARAM wParam, LPARAM lParam) {
	if (number_code == HC_ACTION) {
		KBDLLHOOKSTRUCT *keyboard_event = (KBDLLHOOKSTRUCT *)lParam;
		InputEventKey *event_key = memnew(InputEventKey);

		event_key->set_keycode(_get_godot_keycode(keyboard_event->vkCode));
		event_key->set_pressed((wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN));

		events.push_back(event_key);
	}

	return CallNextHookEx(NULL, number_code, wParam, lParam);
}

/*
I would love to make an "#include" that would give me access to code from:
   https://github.com/godotengine/godot/blob/master/platform/windows/key_mapping_windows.cpp
   https://github.com/godotengine/godot/blob/master/core/os/keyboard.cpp
   https://github.com/godotengine/godot/blob/master/platform/windows/display_server_windows.cpp

But it's not included in "godot_cpp", so I made this adaptation from the Godot.
It's not good but the other option is to copy and adapt many files from Godot
project, which would increase the complexity of the project.
*/
Key _get_godot_keycode(DWORD vkcode) {
	const Key k = vk_map[vkcode];

	if (k) {
		return k;
	}

	return Key::KEY_NONE;
}

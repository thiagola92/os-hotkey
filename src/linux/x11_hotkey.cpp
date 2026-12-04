#include "x11_hotkey.h"
#include "godot_cpp/classes/object.hpp"
#include "godot_cpp/core/binder_common.hpp"
#include "godot_cpp/core/print_string.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "x11_keymap.h"

const char *xinput_name = "XInputExtension";
static xcb_connection_t *connection = nullptr;
static xcb_key_symbols_t *keysyms = nullptr;

void x11_enter_tree() {
	if (connection) {
		WARN_PRINT_ONCE("Ignoring multiple OSHotkey per scene");
		return;
	}

	connection = xcb_connect(NULL, NULL);

	if (xcb_connection_has_error(connection)) {
		xcb_disconnect(connection);
		connection = nullptr;
		WARN_PRINT_ONCE("OSHotkey could not connect to X11");
	}

	keysyms = xcb_key_symbols_alloc(connection);

	if (!_is_xinput_present()) {
		connection = nullptr;
		WARN_PRINT_ONCE("OSHotkey could not detect XInput");
	}

	_request_to_listen();
}

void x11_exit_tree() {
	if (connection) {
		xcb_key_symbols_free(keysyms);
		xcb_disconnect(connection);

		keysyms = nullptr;
		connection = nullptr;
	}
}

void x11_process(OSHotkey *os_hotkey) {
	if (!connection) {
		return;
	}

	xcb_generic_event_t *event = xcb_poll_for_event(connection);

	if (!event) {
		return;
	}

	uint32_t raw_keycode;
	xcb_keysym_t keysym;
	xcb_ge_generic_event_t *generic_event = (xcb_ge_generic_event_t *)event;
	InputEventKey *event_key = memnew(InputEventKey);

	switch (generic_event->event_type) {
		case XCB_INPUT_RAW_KEY_PRESS:
			raw_keycode = ((xcb_input_raw_key_press_event_t *)event)->detail;
			keysym = xcb_key_symbols_get_keysym(keysyms, raw_keycode, 0);

			event_key->set_keycode(_get_godot_keycode(keysym));
			event_key->set_pressed(true);
			std::free(event);

			if (os_hotkey->has(event_key)) {
				os_hotkey->emit_signal("activated", event_key);
			} else {
				memdelete(event_key);
			}

			break;
		case XCB_INPUT_RAW_KEY_RELEASE:
			raw_keycode = ((xcb_input_raw_key_press_event_t *)event)->detail;
			keysym = xcb_key_symbols_get_keysym(keysyms, raw_keycode, 0);

			event_key->set_keycode(_get_godot_keycode(keysym));
			event_key->set_pressed(false);
			std::free(event);

			if (os_hotkey->has(event_key)) {
				os_hotkey->emit_signal("activated", event_key);
			} else {
				memdelete(event_key);
			}

			break;
		default:
			std::free(event);
			memdelete(event_key);
			break;
	}
}

bool _is_xinput_present() {
	xcb_query_extension_cookie_t cookie =
			xcb_query_extension(connection, strlen(xinput_name), xinput_name);
	xcb_query_extension_reply_t *reply = xcb_query_extension_reply(connection, cookie, NULL);

	if (!reply || !reply->present) {
		std::free(reply);
		return false;
	}

	std::free(reply);

	return true;
}

void _request_to_listen() {
	const xcb_setup_t *setup = xcb_get_setup(connection);
	xcb_screen_iterator_t iter = xcb_setup_roots_iterator(setup);
	xcb_screen_t *screen = iter.data;
	xcb_input_xi_event_mask_t events =
			(xcb_input_xi_event_mask_t)(XCB_INPUT_XI_EVENT_MASK_RAW_KEY_PRESS |
					XCB_INPUT_XI_EVENT_MASK_RAW_KEY_RELEASE);
	Mask mask = { XCB_INPUT_DEVICE_ALL_MASTER, 1, events };
	xcb_void_cookie_t cookie = xcb_input_xi_select_events(
			connection, screen->root, 1, (const xcb_input_event_mask_t *)&mask);
	xcb_generic_error_t *error = xcb_request_check(connection, cookie);

	if (error) {
		std::free(error);
		WARN_PRINT_ONCE("OSHotkey request to X11 failed");
		return;
	}

	xcb_flush(connection);
}

/*
I would love to make an "#include" that would give me access to code from:
   https://github.com/godotengine/godot/blob/master/platform/linuxbsd/x11/key_mapping_x11.cpp
   https://github.com/godotengine/godot/blob/master/core/os/keyboard.cpp

But it's not included in "godot_cpp", so I made this adaptation from the Godot.
It's not good but the other option is to copy and adapt many files from Godot
project, which would increase the complexity of the project.
*/
Key _get_godot_keycode(xcb_keysym_t keysym) {
	if (keysym >= 0x20 && keysym < 0x7E) { // ASCII, maps 1-1
		if (keysym > 0x60 && keysym < 0x7B) { // Lowercase ASCII.
			return (Key)(keysym - 32);
		} else {
			return (Key)keysym;
		}
	}

	const Key k = xkeysym_map[keysym];

	if (k) {
		return k;
	}

	return Key::KEY_NONE;
}

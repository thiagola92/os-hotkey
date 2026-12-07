#ifndef X11HOTKEY_H
#define X11HOTKEY_H

#include "../os_hotkey.h"

#include <stdlib.h>
#include <xcb/xcb.h>
#include <xcb/xcb_keysyms.h>
#include <xcb/xinput.h>

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/input_event_key.hpp>

using namespace godot;

// Because xcb_input_event_mask_t doesn't work.
// https://stackoverflow.com/questions/76575480/listening-mouse-events-with-xlib-or-xcb/76576242#comment140826112_76576242
typedef struct Mask {
	xcb_input_device_id_t deviceid;
	uint16_t mask_len;
	xcb_input_xi_event_mask_t mask;
} Mask;

void x11_enter_tree();
void x11_exit_tree();
void x11_process(OSHotkey* os_hotkey);
bool _is_xinput_present();
void _request_to_listen();
Key _get_godot_keycode(xcb_keysym_t keysym);

#endif

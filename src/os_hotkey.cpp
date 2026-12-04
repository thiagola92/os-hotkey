#include <stdlib.h>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/error_macros.hpp>
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/print_string.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/callable.hpp>

#include "os_hotkey.h"

using namespace godot;

#if defined(OS_LINUX)
#include "linux/x11_hotkey.h"

void OSHotkey::_enter_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	x11_enter_tree();
}

void OSHotkey::_exit_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	x11_exit_tree();
}

void OSHotkey::_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	const char *x11 = getenv("DISPLAY");
	const char *wayland = getenv("WAYLAND_DISPLAY");

	if (wayland && !x11) {
		WARN_PRINT_ONCE("OSHotkey doesn't support native Wayland");
		return;
	}

	x11_process(this);
}

#elif defined(OS_WINDOWS)
#include "windows/win32_hotkey.h"

void OSHotkey::_enter_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	win32_enter_tree();
}

void OSHotkey::_exit_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	win32_exit_tree();
}

void OSHotkey::_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	win32_process(this);
}

#else

void OSHotkey::_enter_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	WARN_PRINT_ONCE("OSHotkey not implemented for this OS");
}

void OSHotkey::_exit_tree() {}

void OSHotkey::_process(double delta) {}

#endif

void OSHotkey::set_events(TypedArray<InputEvent> p_events) {
	events = p_events;
}

TypedArray<InputEvent> OSHotkey::get_events() {
	return events;
}

bool OSHotkey::has(InputEventKey *p_e) {
	for (int i = 0; i < events.size(); i++) {
		InputEventKey *e = Object::cast_to<InputEventKey>(events[i]);

		if (keys_match(e, p_e)) {
			return true;
		}
	}

	return false;
}

bool OSHotkey::keys_match(InputEventKey *e1, InputEventKey *e2) {
	return ((e1->is_pressed() == e2->is_pressed()) &&
			(e1->is_command_or_control_pressed() == e2->is_command_or_control_pressed()) &&
			(e1->is_alt_pressed() == e2->is_alt_pressed()) &&
			(e1->is_shift_pressed() == e2->is_shift_pressed()) &&
			(e1->is_ctrl_pressed() == e2->is_ctrl_pressed()) &&
			(e1->is_meta_pressed() == e2->is_meta_pressed()) &&
			(e1->get_keycode() == e2->get_keycode()));
}

void OSHotkey::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_events", "events"), &OSHotkey::set_events);
	ClassDB::bind_method(D_METHOD("get_events"), &OSHotkey::get_events);

	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "events"), "set_events", "get_events");

	ADD_SIGNAL(MethodInfo("activated", PropertyInfo(Variant::OBJECT, "hotkey")));
}

OSHotkey::OSHotkey() {}

OSHotkey::~OSHotkey() {}

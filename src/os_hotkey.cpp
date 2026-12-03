#include <stdlib.h>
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
	x11_enter_tree();
}

void OSHotkey::_exit_tree() {
	x11_exit_tree();
}

void OSHotkey::_process(double delta) {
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
	win32_enter_tree();
}

void OSHotkey::_exit_tree() {
	win32_exit_tree();
}

void OSHotkey::_process(double delta) {
	win32_process(this);
}

#else

void OSHotkey::_enter_tree() {
	WARN_PRINT_ONCE("OSHotkey not implemented for this OS");
}

void OSHotkey::_exit_tree() {}

void OSHotkey::_process(double delta) {}

#endif

void OSHotkey::_bind_methods() {
	ClassDB::bind_method(D_METHOD("set_events", "events"), &OSHotkey::set_events);
	ClassDB::bind_method(D_METHOD("get_events"), &OSHotkey::get_events);

	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "events"), "set_events", "get_events");

	ADD_SIGNAL(MethodInfo("pressed", PropertyInfo(Variant::OBJECT, "hotkey")));
}

void OSHotkey::set_events(TypedArray<InputEvent> p_events) {
	events = p_events;
}

TypedArray<InputEvent> OSHotkey::get_events() {
	return events;
}

OSHotkey::OSHotkey() {}

OSHotkey::~OSHotkey() {}

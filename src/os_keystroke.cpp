#include "os_keystroke.h"

#include <stdlib.h>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/error_macros.hpp>
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/core/print_string.hpp>

using namespace godot;

// https://refactoring.guru/design-patterns/singleton/cpp/example
OSKeystroke *OSKeystroke::singleton = nullptr;

OSKeystroke *OSKeystroke::get_singleton() {
	if (singleton == nullptr) {
		singleton = memnew(OSKeystroke);
	}

	return singleton;
}

#if defined(OS_WINDOWS)
#include "windows/win32_keystroke.h"

Error OSKeystroke::start_listen() {
	return start_listen_win32();
}

void OSKeystroke::stop_listen() {
	stop_listen_win32();
}

InputEvent *OSKeystroke::get_event() {
	return get_win32_event();
}

#elif defined(OS_LINUX)
#include "linux/x11_keystroke.h"

Error OSKeystroke::start_listen() {
	const char *x11 = getenv("DISPLAY");
	const char *wayland = getenv("WAYLAND_DISPLAY");

	if (wayland && !x11) {
		WARN_PRINT_ONCE("OSShortcut doesn't support native Wayland");
		return ERR_UNAVAILABLE;
	}

	return start_listen_x11();
}

void OSKeystroke::stop_listen() {
	const char *x11 = getenv("DISPLAY");
	const char *wayland = getenv("WAYLAND_DISPLAY");

	if (wayland && !x11) {
		WARN_PRINT_ONCE("OSShortcut doesn't support native Wayland");
		return;
	}

	stop_listen_x11();
}

InputEvent *OSKeystroke::get_event() {
	const char *x11 = getenv("DISPLAY");
	const char *wayland = getenv("WAYLAND_DISPLAY");

	if (wayland && !x11) {
		WARN_PRINT_ONCE("OSShortcut doesn't support native Wayland");
		return nullptr;
	}

	return get_x11_event();
}

#else

Error OSKeystroke::start_listen() {
	WARN_PRINT_ONCE("OSKeystroke not implemented for this OS");
	return ERR_UNAVAILABLE;
}

void OSKeystroke::stop_listen() {}

InputEvent *OSKeystroke::get_event() {
	return nullptr;
}

#endif

void OSKeystroke::_bind_methods() {
	ClassDB::bind_static_method("OSKeystroke", D_METHOD("get_singleton"), &OSKeystroke::get_singleton);
	ClassDB::bind_method(D_METHOD("start_listen"), &OSKeystroke::start_listen);
	ClassDB::bind_method(D_METHOD("stop_listen"), &OSKeystroke::stop_listen);
	ClassDB::bind_method(D_METHOD("get_event"), &OSKeystroke::get_event);
}

OSKeystroke::OSKeystroke() {}

OSKeystroke::~OSKeystroke() {}

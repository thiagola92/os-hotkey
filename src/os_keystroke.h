#ifndef OSKEYSTROKE_H
#define OSKEYSTROKE_H

#include <godot_cpp/classes/input_event.hpp>

namespace godot {

class OSKeystroke : public Object {
	GDCLASS(OSKeystroke, Object)

private:
	static OSKeystroke *singleton;

	OSKeystroke();
	~OSKeystroke();

protected:
	static void _bind_methods();

public:
	static OSKeystroke *get_singleton();

	static Error start_listen();
	static void stop_listen();
	static InputEvent *get_event();
};

} // namespace godot

#endif

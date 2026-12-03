#ifndef OSHOTKEY_H
#define OSHOTKEY_H

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>

namespace godot {

class OSHotkey : public Control {
	GDCLASS(OSHotkey, Control)

private:
protected:
	static void _bind_methods();

public:
	OSHotkey();
	~OSHotkey();

	void _enter_tree() override;
	void _exit_tree() override;
	void _process(double delta) override;
};

} // namespace godot

#endif

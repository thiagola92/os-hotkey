#ifndef OSHOTKEY_H
#define OSHOTKEY_H

#include "godot_cpp/classes/input_event_key.hpp"
#include "godot_cpp/variant/typed_array.hpp"

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/input_event.hpp>

namespace godot {

	class OSHotkey: public Control {
		GDCLASS(OSHotkey, Control)

	private:
	protected:
		static void _bind_methods();

		void set_events(TypedArray<InputEvent> p_events);
		TypedArray<InputEvent> get_events();

	public:
		TypedArray<InputEvent> events;

		// Overrides.
		void _enter_tree() override;
		void _exit_tree() override;
		void _process(double delta) override;

		// Utility.
		bool has(InputEventKey* e);
		bool keys_match(InputEventKey* e1, InputEventKey* e2);

		OSHotkey();
		~OSHotkey();
	};

} // namespace godot

#endif

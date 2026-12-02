class_name OSKeystrokeNode
extends Control


## [Control] to be focused when the application lose focus.
@export var target_focus: Control:
	set(t):
		if target_focus:
			target_focus.tree_exiting.disconnect(_remove_target_focus)
			
		target_focus = t
		
		if target_focus:
			target_focus.focus_mode = Control.FOCUS_ALL
			target_focus.tree_exiting.connect(_remove_target_focus)

## When [code]true[/code], the last focused [Control] relase the focus
## when the applcation lose focus. This is highly recommended because
## user input in another applications could accidentally
## input the last focused [Control].
## [br][br]
## [b]For example[/b]: A user click a [Button] in Godot window and them decide to start
## writing some text into another application. If they press [constant KEY_ENTER],
## the [Button] (last focused [Control]) would be pressed.
@export var release_focus: bool = true

## When [code]true[/code], the focus is restored to the last focused [Control]
## before application lose focus.
@export var restore_focus: bool = false

var _last_focus: Control


func _ready() -> void:
	var error: int = OSKeystroke.start_listen()
	
	if error != OK:
		push_error("Fail to start listening for keystrokes (error: %s)" % error)


func _exit_tree() -> void:
	OSKeystroke.stop_listen()


func _notification(what: int) -> void:
	if what == NOTIFICATION_APPLICATION_FOCUS_OUT:
		_last_focus = get_viewport().gui_get_focus_owner()
		
		if release_focus and _last_focus:
			_last_focus.release_focus()
		
		if target_focus:
			target_focus.grab_focus()
	elif what == NOTIFICATION_APPLICATION_FOCUS_IN:
		if restore_focus and _last_focus:
			_last_focus.grab_focus()


func _process(_delta: float) -> void:
	# Get event from queue.
	var event: InputEvent = OSKeystroke.get_event()
	
	if not event:
		return
	
	if event is InputEventKey:
		_process_event_key(event)


func _process_event_key(event: InputEventKey) -> void:
	# On Windows, it is always the Alt key.
	if OS.get_name() == "Windows" and event.keycode == KEY_MENU:
		event.keycode = KEY_ALT
	
	# INFO:
	# On Windows, Godot CONSUME events while window has focus, which means
	# that we NEVER receive events while window has focus.
	# On Linux, Godot LISTEN for events while window has focus, which means
	# that we ALSO receive events while window has focus.
	#
	# So to avoid receiving two times the same input on Linux,
	# we ignore when the window has focus.
	if get_window().has_focus():
		return
	
	event.alt_pressed = Input.is_key_pressed(KEY_ALT) and event.keycode != KEY_ALT
	event.ctrl_pressed = Input.is_key_pressed(KEY_CTRL) and event.keycode != KEY_CTRL
	event.meta_pressed = Input.is_key_pressed(KEY_META) and event.keycode != KEY_META
	event.shift_pressed = Input.is_key_pressed(KEY_SHIFT) and event.keycode != KEY_SHIFT
	event.echo = Input.is_key_pressed(event.keycode) and event.pressed
	
	Input.parse_input_event(event)
	Input.flush_buffered_events()
	print(event)


func _remove_target_focus() -> void:
	target_focus = null

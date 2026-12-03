extends Node


func _ready() -> void:
	pass


func _on_os_hotkey_pressed(hotkey: Object) -> void:
	print("<< ", hotkey)
	
	if not $OSHotkey.events.is_empty():
		print("equal: ", $OSHotkey.events[0] == hotkey)
		print(".keycode: ", $OSHotkey.events[0].keycode == hotkey.keycode)

func _on_line_edit_gui_input(event: InputEvent) -> void:
	if event is InputEventKey:
		print(">> ", event)
		$OSHotkey.events = [event]

extends Node


func _ready() -> void:
	pass


@warning_ignore("unused_parameter")
func _on_line_edit_gui_input(event: InputEvent) -> void:
	if event is InputEventKey:
		print("Registered ", event)
		$OSHotkey.events = [event]


@warning_ignore("unused_parameter")
func _on_os_hotkey_activated(hotkey: Object) -> void:
	print("Activated: ", hotkey)

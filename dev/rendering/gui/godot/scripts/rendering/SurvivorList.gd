extends VBoxContainer

signal survivor_chosen(survivor_id: int)

var _ids: Array = []
var _buttons := {}   # survivor id -> Button


## Called every frame by Main. Rebuilds the buttons only when the set of survivors changes.
func refresh(survivors: Array, selected_id: int) -> void:
	var ids: Array = survivors.map(func(s: Dictionary) -> int: return s["id"])
	if ids != _ids:
		_rebuild(ids)
	for id: int in _buttons:
		_buttons[id].set_pressed_no_signal(id == selected_id)


func _rebuild(ids: Array) -> void:
	for child in get_children():
		child.queue_free()
	_buttons.clear()
	_ids = ids

	for id: int in ids:
		var button         := Button.new()
		button.text         = "Survivor #%d" % id
		button.toggle_mode  = true
		button.pressed.connect(func() -> void: survivor_chosen.emit(id))
		add_child(button)
		_buttons[id] = button

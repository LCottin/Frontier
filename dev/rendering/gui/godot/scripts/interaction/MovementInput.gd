extends RefCounted
## Turns held keys into move commands for the selected survivor.
##
## Knows only two things: the simulation (to send commands) and the
## SelectionManager (to know who). Main calls `process(delta)` each frame.
## The core stays the authority: this class never computes a position.

const SelectionManager := preload("res://scripts/interaction/SelectionManager.gd")

var _simulation     : Object
var _selection      : SelectionManager
var _last_direction := -1
var _last_survivor_id := SelectionManager.NO_SELECTION

func _init(simulation: Object, selection: SelectionManager) -> void:
	_simulation = simulation
	_selection  = selection


func process(_delta: float) -> void:
	var id: int = _selection.selected_id
	var direction := _current_direction()
	if id == _last_survivor_id and direction == _last_direction:
		return

	if _last_survivor_id >= 0:
		_simulation.stopMoveSurvivor(_last_survivor_id)

	_last_survivor_id = id
	_last_direction = direction

	if id >= 0 and direction >= 0:
		_simulation.startMoveSurvivor(id, direction)


func _current_direction() -> int:
	var horizontal := 0
	var vertical := 0

	if Input.is_action_pressed("move_right"):
		horizontal += 1
	if Input.is_action_pressed("move_left"):
		horizontal -= 1
	if Input.is_action_pressed("move_down"):
		vertical += 1
	if Input.is_action_pressed("move_up"):
		vertical -= 1

	if vertical < 0:
		if horizontal > 0: return 4
		if horizontal < 0: return 5
		return 0
	if vertical > 0:
		if horizontal > 0: return 6
		if horizontal < 0: return 7
		return 2
	if horizontal > 0: return 1
	if horizontal < 0: return 3
	return -1

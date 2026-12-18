extends RefCounted
## Turns held keys into move commands for the selected survivor.
##
## Knows only two things: the simulation (to send commands) and the
## SelectionManager (to know who). Main just calls `process(delta)`.
## The core stays the authority: this class never computes a position.

const SelectionManager := preload("res://scripts/interaction/SelectionManager.gd")

## Seconds between two cell steps while a key is held (independent of FPS).
const STEP_INTERVAL := 0.12

# [input action, command name exposed by SimulationController]
const COMMANDS := [
	["move_up",    "moveSurvivorUp"],
	["move_down",  "moveSurvivorDown"],
	["move_left",  "moveSurvivorLeft"],
	["move_right", "moveSurvivorRight"],
]

var _simulation: Object
var _selection:  SelectionManager
var _cooldown := 0.0


func _init(simulation: Object, selection: SelectionManager) -> void:
	_simulation = simulation
	_selection  = selection


func process(delta: float) -> void:
	_cooldown = maxf(0.0, _cooldown - delta)
	if (_selection.selected_id == SelectionManager.NO_SELECTION) or (_cooldown > 0.0):
		return

	for command: Array in COMMANDS:
		if Input.is_action_pressed(command[0]):
			_simulation.call(command[1], _selection.selected_id)
	_cooldown += STEP_INTERVAL   

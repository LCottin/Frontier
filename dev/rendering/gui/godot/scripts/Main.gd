extends Node3D
## Glue between the simulation and the views. Contains no visual details:
##   WorldLayout      cell <-> scene units
##   TerrainTheme     what each terrain looks like (data)
##   TerrainView      ground and props
##   SurvivorView     one survivor
##   LightingRig      sky and sun
##   SelectionManager which survivor is selected
##   SurvivorPicker   which survivor is under the mouse

const WorldLayout       := preload("res://scripts/rendering/WorldLayout.gd")
const TerrainView       := preload("res://scripts/rendering/TerrainView.gd")
const SurvivorView      := preload("res://scripts/rendering/SurvivorView.gd")
const LightingRig       := preload("res://scripts/rendering/LightingRig.gd")
const SurvivorPanel     := preload("res://scripts/rendering/SurvivorPanel.gd")
const CameraController  := preload("res://scripts/rendering/CameraController.gd")
const SurvivorList      := preload("res://scripts/rendering/SurvivorList.gd")
const ResourcePanel     := preload("res://scripts/rendering/ResourcePanel.gd")

const SelectionManager  := preload("res://scripts/interaction/SelectionManager.gd")
const SurvivorPicker    := preload("res://scripts/interaction/SurvivorPicker.gd")
const MovementInput     := preload("res://scripts/interaction/MovementInput.gd")

const TICK_DURATION       := 0.1
const MAX_TICKS_PER_FRAME := 5

@onready var simulation_controller = $SimulationController

var accumulator :=     0.0
var paused :=          false
var speed:=            1.0
var layout:            WorldLayout
var survivor_picker:   SurvivorPicker
var selection_manager: SelectionManager
var survivor_panel:    SurvivorPanel
var resource_panel:    ResourcePanel
var survivor_list:     SurvivorList
var survivor_views:    Dictionary = {}
var info_label:        Label
var tick_label:        Label
var latest_snapshot:   Dictionary
var camera:            CameraController
var movement_input:    MovementInput

func _ready() -> void:
	update_snapshot()
	var world_config: Dictionary = simulation_controller.getWorldConfiguration()
	if latest_snapshot.is_empty():
		selection_manager = SelectionManager.new()
		_create_ui()
		info_label.text = "Simulation unavailable (see Godot output)"
		set_process(false)
		set_process_unhandled_input(false)
		return

	layout            = WorldLayout.new(Vector2(world_config["world_width"], world_config["world_height"]))
	survivor_picker   = SurvivorPicker.new()
	selection_manager = SelectionManager.new()
	camera            = CameraController.new()
	resource_panel    = ResourcePanel.new()
	movement_input    = MovementInput.new(simulation_controller, selection_manager)

	add_child(camera)
	camera.configure(layout.get_world_rect(), layout.cell_size)
	selection_manager.selection_changed.connect(_on_selection_changed)

	add_child(LightingRig.new())
	_create_terrain(world_config)
	_create_ui()
	_sync_survivor_views()
	_refresh_view()


func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var id := survivor_picker.pick(camera, layout, event.position, latest_snapshot["survivors"])
		selection_manager.select(id)


## The one place where selection and camera meet.
func _on_selection_changed(survivor_id: int) -> void:
	camera.follow(survivor_views.get(survivor_id))
	resource_panel.set_survivor(survivor_id)


func _process(delta: float) -> void:
	movement_input.process(delta)
	if not paused:
		accumulator += delta * speed
		var ticks := 0
		while accumulator >= TICK_DURATION and ticks < MAX_TICKS_PER_FRAME:
			_step_simulation()
			accumulator -= TICK_DURATION
			ticks += 1
		if ticks == MAX_TICKS_PER_FRAME:
			accumulator = 0.0
	_refresh_view()

	# Position inside the current tick: what makes motion smooth at any frame rate.
	var alpha := accumulator / TICK_DURATION
	for view in survivor_views.values():
		view.render(alpha)


## One simulation tick. Every tick is pushed to the views, even when several
## run in the same frame, so the interpolation always spans exactly one tick.
func _step_simulation() -> void:
	simulation_controller.update()
	update_snapshot()
	_sync_survivor_views()


func _create_terrain(world_config: Dictionary) -> void:
	# The terrain does not change: it is read once.
	var terrain_view := TerrainView.new()
	terrain_view.name = "Terrain"
	add_child(terrain_view)
	terrain_view.build(
		layout,
		world_config)


func _create_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)

	var panel := PanelContainer.new()
	panel.position            = Vector2(18, 18)
	panel.custom_minimum_size = Vector2(310, 150)
	layer.add_child(panel)

	survivor_panel = SurvivorPanel.new()
	survivor_panel.set_selection(selection_manager)
	layer.add_child(survivor_panel)

	if resource_panel != null:
		resource_panel.setup(simulation_controller)
		add_child(resource_panel)

	var column := VBoxContainer.new()
	column.add_theme_constant_override("separation", 8)
	panel.add_child(column)

	tick_label      = Label.new()
	tick_label.text = "YEAR 1  ·  DAY 1"
	tick_label.add_theme_font_size_override("font_size", 18)
	column.add_child(tick_label)

	var separator := HSeparator.new()
	column.add_child(separator)

	info_label      = Label.new()
	info_label.text = "Settlement"
	info_label.add_theme_font_size_override("font_size", 14)
	column.add_child(info_label)

	survivor_list = SurvivorList.new()
	survivor_list.survivor_chosen.connect(selection_manager.select)
	column.add_child(survivor_list)

	var advance_button := Button.new()
	advance_button.text = "Advance one day"
	advance_button.pressed.connect(_on_advance_pressed)
	column.add_child(advance_button)


func update_snapshot() -> void:
	latest_snapshot = simulation_controller.getSnapshot()


func _on_advance_pressed() -> void:
	_step_simulation()
	_refresh_view()


func _refresh_view() -> void:
	update_snapshot()
	survivor_panel.refresh(latest_snapshot["survivors"])
	survivor_list.refresh(latest_snapshot["survivors"], selection_manager.selected_id)
	tick_label.text = "FRONTIER  ·  DAY %d" % int(latest_snapshot["tick"])

	var lines := PackedStringArray()
	lines.append("SETTLERS")
	lines.append("")
	if latest_snapshot["survivors"].is_empty():
		lines.append("No survivors remain.")
	info_label.text = "\n".join(lines)


## Creates / removes the views to match the latest snapshot, then gives each one
## the exact position of this tick.
func _sync_survivor_views() -> void:
	var alive_ids: Dictionary = {}
	for survivor: Dictionary in latest_snapshot["survivors"]:
		var survivor_id: int = survivor["id"]
		alive_ids[survivor_id] = true

		if not survivor_views.has(survivor_id):
			var view := SurvivorView.new()
			add_child(view)
			view.setup(layout, survivor_id)
			survivor_views[survivor_id] = view

		survivor_views[survivor_id].push_state(survivor["precise_position"])

	for survivor_id: int in survivor_views.keys():
		if not alive_ids.has(survivor_id):
			survivor_views[survivor_id].queue_free()
			survivor_views.erase(survivor_id)

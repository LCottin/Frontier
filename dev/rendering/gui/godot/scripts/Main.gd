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
const SelectionManager  := preload("res://scripts/interaction/SelectionManager.gd")
const SurvivorPicker    := preload("res://scripts/interaction/SurvivorPicker.gd")

@onready var simulation_controller = $SimulationController
@onready var camera: Camera3D      = $Camera3D

var layout:            WorldLayout
var survivor_picker:   SurvivorPicker
var selection_manager: SelectionManager
var survivor_panel:    SurvivorPanel
var survivor_views:    Dictionary = {}
var info_label:        Label
var tick_label:        Label
var latest_snapshot:   Dictionary

func _ready() -> void:
	update_snapshot()
	var world_config: Dictionary = simulation_controller.getWorldConfiguration()
	if latest_snapshot.is_empty():
		_create_ui()
		info_label.text = "Simulation unavailable (see Godot output)"
		return

	layout            = WorldLayout.new(Vector2(world_config["world_width"], world_config["world_height"]))
	survivor_picker   = SurvivorPicker.new()
	selection_manager = SelectionManager.new()

	add_child(LightingRig.new())
	_create_terrain(world_config)
	_create_camera()
	_create_ui()
	_refresh_view()


func _unhandled_input(event: InputEvent) -> void:
	if event is InputEventMouseButton and event.pressed and event.button_index == MOUSE_BUTTON_LEFT:
		var id := survivor_picker.pick(camera, layout,  event.position, latest_snapshot["survivors"])
		if id == SelectionManager.NO_SELECTION:
			selection_manager.clear()
		else:
			selection_manager.select(id)


func _process(delta: float) -> void:
	if Input.is_action_pressed("move_down"):
		simulation_controller.moveSurvivorDown()
	if Input.is_action_pressed("move_up"):
		simulation_controller.moveSurvivorUp()
	if Input.is_action_pressed("move_left"):
		simulation_controller.moveSurvivorLeft()
	if Input.is_action_pressed("move_right"):
		simulation_controller.moveSurvivorRight()
	_refresh_view()


func _create_terrain(world_config: Dictionary) -> void:
	# The terrain does not change: it is read once.
	var terrain_view := TerrainView.new()
	terrain_view.name = "Terrain"
	add_child(terrain_view)
	terrain_view.build(
		layout,
		world_config)


func _create_camera() -> void:
	camera.projection = Camera3D.PROJECTION_ORTHOGONAL
	camera.size       = WorldLayout.PLATFORM_SIZE + 1.0
	camera.position   = Vector3(8.5, 10.5, 12.0)
	camera.look_at(Vector3.ZERO, Vector3.UP)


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

	var advance_button := Button.new()
	advance_button.text = "Advance one day"
	advance_button.pressed.connect(_on_advance_pressed)
	column.add_child(advance_button)

func update_snapshot() -> void:
	latest_snapshot = simulation_controller.getSnapshot()

func _on_advance_pressed() -> void:
	simulation_controller.update()
	_refresh_view()


func _refresh_view() -> void:
	update_snapshot()
	survivor_panel.refresh(latest_snapshot["survivors"])
	tick_label.text = "FRONTIER  ·  DAY %d" % int(latest_snapshot["tick"])

	var lines := PackedStringArray()
	lines.append("SETTLERS")
	lines.append("")

	var alive_ids: Dictionary = {}
	for survivor: Dictionary in latest_snapshot["survivors"]:
		var survivor_id: int = survivor["id"]
		var cell: Vector2    = survivor["position"]
		alive_ids[survivor_id] = true
		_update_survivor_visual(survivor_id, cell)

	for survivor_id: int in survivor_views.keys():
		if not alive_ids.has(survivor_id):
			survivor_views[survivor_id].queue_free()
			survivor_views.erase(survivor_id)

	if alive_ids.is_empty():
		lines.append("No survivors remain.")
	info_label.text = "\n".join(lines)


func _update_survivor_visual(survivor_id: int, cell: Vector2) -> void:
	if not survivor_views.has(survivor_id):
		var view := SurvivorView.new()
		add_child(view)
		view.setup(layout, survivor_id)
		survivor_views[survivor_id] = view

	survivor_views[survivor_id].show_at(cell)

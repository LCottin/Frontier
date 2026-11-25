extends Node3D

const PLATFORM_SIZE   := 12.0   # on-screen size of the longest world side
const SURVIVOR_HEIGHT := 0.72

@onready var simulation_controller = $SimulationController
@onready var camera: Camera3D      = $Camera3D

var survivor_nodes: Dictionary = {}
var world_size:  Vector2 = Vector2.ONE   # in simulation cells
var world_scale: float   = 1.0           # simulation cell -> scene units
var info_label: Label
var tick_label: Label

func _ready() -> void:
	var snapshot: Dictionary = simulation_controller.getSnapshot()

	_create_world(snapshot)
	_create_ui()

	if snapshot.is_empty():
		info_label.text = "Simulation unavailable (see the Godot output for the error)"
		return

	_refresh_view()


func _create_world(snapshot: Dictionary) -> void:
	if not snapshot.is_empty():
		world_size = Vector2(snapshot["world_width"], snapshot["world_height"])
	world_scale = PLATFORM_SIZE / maxf(world_size.x, world_size.y)

	var platform := MeshInstance3D.new()
	var plane    := PlaneMesh.new()
	plane.size    = world_size * world_scale
	platform.mesh = plane

	var ground_material          := StandardMaterial3D.new()
	ground_material.albedo_color  = Color(0.28, 0.39, 0.29)
	ground_material.roughness     = 1.0
	platform.material_override    = ground_material
	add_child(platform)

	camera.projection = Camera3D.PROJECTION_ORTHOGONAL
	camera.size       = PLATFORM_SIZE + 1.0
	camera.position   = Vector3(8.5, 10.5, 12.0)
	camera.look_at(Vector3.ZERO, Vector3.UP)

	var sun := DirectionalLight3D.new()
	sun.rotation_degrees = Vector3(-52.0, -35.0, 0.0)
	sun.light_energy     = 1.2
	sun.shadow_enabled   = true
	add_child(sun)


func _create_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)

	var panel := PanelContainer.new()
	panel.position            = Vector2(16, 16)
	panel.custom_minimum_size = Vector2(340, 180)
	layer.add_child(panel)

	var column := VBoxContainer.new()
	panel.add_child(column)

	tick_label      = Label.new()
	tick_label.text = "Simulation tick: 0"
	column.add_child(tick_label)

	info_label      = Label.new()
	info_label.text = "Survivors"
	info_label.add_theme_font_size_override("font_size", 15)
	column.add_child(info_label)

	var advance_button := Button.new()
	advance_button.text = "Advance one simulation tick"
	advance_button.pressed.connect(_on_advance_pressed)
	column.add_child(advance_button)


func _on_advance_pressed() -> void:
	simulation_controller.update()
	_refresh_view()


func _refresh_view() -> void:
	var snapshot: Dictionary = simulation_controller.getSnapshot()
	tick_label.text = "Simulation tick: %d" % int(snapshot["tick"])

	var lines := PackedStringArray()
	lines.append("ID   HEALTH   SATIETY   CELL (X, Y)")

	var alive_ids := {}

	for survivor: Dictionary in snapshot["survivors"]:
		var survivor_id: int = survivor["id"]
		var cell: Vector2    = survivor["position"]

		lines.append("%d    %5.1f      %5.1f       (%d, %d)" % [
			survivor_id,
			survivor["health"],
			survivor["satiety"],
			int(cell.x),
			int(cell.y)
		])
		alive_ids[survivor_id] = true
		_update_survivor_visual(survivor_id, cell)

	# Survivors that died are no longer in the snapshot: drop their visuals
	for survivor_id: int in survivor_nodes.keys():
		if not alive_ids.has(survivor_id):
			survivor_nodes[survivor_id].queue_free()
			survivor_nodes.erase(survivor_id)

	info_label.text = "\n".join(lines)


func _cell_to_scene(cell: Vector2) -> Vector3:
	# Centre of the cell, with the world centred on the platform
	var centred := (cell + Vector2(0.5, 0.5) - world_size * 0.5) * world_scale
	return Vector3(centred.x, SURVIVOR_HEIGHT, centred.y)


func _update_survivor_visual(survivor_id: int, cell: Vector2) -> void:
	if not survivor_nodes.has(survivor_id):
		var body    := MeshInstance3D.new()
		var capsule := CapsuleMesh.new()
		capsule.radius = 0.28
		capsule.height = 1.35
		body.mesh      = capsule

		var material := StandardMaterial3D.new()
		material.albedo_color  = _survivor_color(survivor_id)
		material.roughness     = 0.85
		body.material_override = material
		add_child(body)
		survivor_nodes[survivor_id] = body

	var visual: MeshInstance3D = survivor_nodes[survivor_id]
	visual.position = _cell_to_scene(cell)


func _survivor_color(survivor_id: int) -> Color:
	var colors := [Color(0.82, 0.67, 0.43), Color(0.42, 0.65, 0.82), Color(0.78, 0.48, 0.43), Color(0.67, 0.72, 0.48)]
	return colors[(survivor_id - 1) % colors.size()]

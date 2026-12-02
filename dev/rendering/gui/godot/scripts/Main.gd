extends Node3D

const PLATFORM_SIZE              := 12.0
const SURVIVOR_HEIGHT_IN_CELLS   := 1.25
const TREE_HEIGHT_IN_CELLS       := 1.35
const TREE_DENSITY               := 0.30
const TERRAIN_TEXTURES           := {
	0: "res://assets/grass.png",  # Terrain::GRASS
	1: "res://assets/water.png",  # Terrain::WATER
	2: "res://assets/forest.png"  # Terrain::FOREST
}

@onready var simulation_controller = $SimulationController
@onready var camera: Camera3D      = $Camera3D

var survivor_nodes: Dictionary  = {}
var world_size                  := Vector2.ONE
var world_scale                 := 1.0
var info_label: Label
var tick_label: Label
var terrain_root: Node3D
var survivor_texture: Texture2D
var tree_texture: Texture2D


func _ready() -> void:
	var snapshot: Dictionary = simulation_controller.getSnapshot()
	if snapshot.is_empty():
		_create_ui()
		info_label.text = "Simulation unavailable (see Godot output)"
		return

	world_size       = Vector2(snapshot["world_width"], snapshot["world_height"])
	world_scale      = PLATFORM_SIZE / maxf(world_size.x, world_size.y)
	survivor_texture = load("res://assets/survivor.png")
	tree_texture     = load("res://assets/pine.png")

	_create_lighting()
	_create_terrain(snapshot)
	_create_camera()
	_create_ui()
	_refresh_view()


func _create_lighting() -> void:
	var world_environment           := WorldEnvironment.new()
	var environment                 := Environment.new()
	environment.background_mode      = Environment.BG_SKY
	environment.sky                  = Sky.new()
	environment.sky.sky_material     = ProceduralSkyMaterial.new()
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color  = Color(0.72, 0.78, 0.83)
	environment.ambient_light_energy = 0.65
	environment.tonemap_mode         = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_exposure     = 1.05
	world_environment.environment    = environment
	add_child(world_environment)

	var sun := DirectionalLight3D.new()
	sun.rotation_degrees                = Vector3(-48.0, -32.0, 0.0)
	sun.light_energy                    = 1.25
	sun.light_color                     = Color(1.0, 0.91, 0.76)
	sun.shadow_enabled                  = true
	sun.directional_shadow_max_distance = 30.0
	sun.directional_shadow_mode         = DirectionalLight3D.SHADOW_PARALLEL_4_SPLITS
	add_child(sun)


func _create_camera() -> void:
	camera.projection = Camera3D.PROJECTION_ORTHOGONAL
	camera.size       = PLATFORM_SIZE + 1.0
	camera.position   = Vector3(8.5, 10.5, 12.0)
	camera.look_at(Vector3.ZERO, Vector3.UP)


func _create_terrain(snapshot: Dictionary) -> void:
	terrain_root      = Node3D.new()
	terrain_root.name = "Terrain"
	add_child(terrain_root)

	var terrain_values: Array = snapshot["terrain"]

	# A subtle base prevents tiny seams between independently batched cell meshes.
	var base := MeshInstance3D.new()
	var base_mesh             := PlaneMesh.new()
	var base_material         := StandardMaterial3D.new()
	base.name                  = "WorldBase"
	base_mesh.size             = Vector2(world_size.x * world_scale, world_size.y * world_scale)
	base_material.albedo_color = Color(0.16, 0.20, 0.13)
	base_material.roughness    = 1.0
	base_mesh.material         = base_material
	base.mesh                  = base_mesh
	base.position.y            = -0.06 * world_scale
	terrain_root.add_child(base)

	var counts := [0, 0, 0]
	for terrain_id: int in terrain_values:
		if terrain_id >= 0 and terrain_id < counts.size():
			counts[terrain_id] += 1

	var multi_meshes: Array[MultiMesh] = []
	for terrain_id: int in range(3):
		var material                        := StandardMaterial3D.new()
		material.albedo_texture              = load(TERRAIN_TEXTURES[terrain_id])
		material.roughness                   = 1.0
		material.metallic                    = 0.0
		material.texture_filter              = BaseMaterial3D.TEXTURE_FILTER_LINEAR
		material.vertex_color_use_as_albedo  = true

		var tile_mesh := PlaneMesh.new()
		tile_mesh.size     = Vector2(world_scale, world_scale)
		tile_mesh.material = material

		var multi_mesh := MultiMesh.new()
		multi_mesh.transform_format   = MultiMesh.TRANSFORM_3D
		multi_mesh.mesh               = tile_mesh
		multi_mesh.use_colors         = true
		multi_mesh.instance_count     = counts[terrain_id]

		var instance := MultiMeshInstance3D.new()
		instance.name      = ["Grass", "Water", "Forest"][terrain_id]
		instance.multimesh = multi_mesh
		terrain_root.add_child(instance)

		multi_meshes.append(multi_mesh)

	var write_indices := [0, 0, 0]
	for cell_index: int in range(terrain_values.size()):
		var terrain_id: int = int(terrain_values[cell_index])
		if terrain_id < 0 or terrain_id >= multi_meshes.size():
			continue

		var x             := cell_index % int(world_size.x)
		var y             := int(cell_index / int(world_size.x))
		var centered      := (Vector2(x + 0.5, y + 0.5) - world_size * 0.5) * world_scale
		var quarter_turns := (cell_index * 7) % 4
		var tile_basis    := Basis(Vector3.UP, deg_to_rad(90.0 * quarter_turns))
		var transform     := Transform3D(tile_basis, Vector3(centered.x, -0.025 * world_scale, centered.y))

		var multi_mesh: MultiMesh = multi_meshes[terrain_id]
		multi_mesh.set_instance_transform(write_indices[terrain_id], transform)

		# Small deterministic tint variation helps break up the repeated texture.
		var variation := 0.94 + float((cell_index * 37) % 13) / 100.0
		multi_mesh.set_instance_color(write_indices[terrain_id], Color(variation, variation, variation, 1.0))
		write_indices[terrain_id] += 1

		# Forest cells occasionally receive a small pine prop. The simulation
		# still owns only the FOREST terrain type; this is purely presentation.
		if terrain_id == 2 and float((cell_index * 13) % 100) / 100.0 < TREE_DENSITY:
			_create_tree(Vector3(centered.x, TREE_HEIGHT_IN_CELLS / 3 * world_scale, centered.y), cell_index)


func _create_tree(position: Vector3, cell_index: int) -> void:
	var tree := Sprite3D.new()
	tree.name           = "Pine_%d" % cell_index
	tree.texture        = tree_texture
	tree.pixel_size     = (world_scale * TREE_HEIGHT_IN_CELLS) / float(tree_texture.get_height())
	tree.billboard      = BaseMaterial3D.BILLBOARD_ENABLED
	tree.shaded         = true
	tree.alpha_cut      = SpriteBase3D.ALPHA_CUT_DISCARD
	tree.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR
	tree.position       = position
	terrain_root.add_child(tree)


func _create_ui() -> void:
	var layer := CanvasLayer.new()
	add_child(layer)

	var panel := PanelContainer.new()
	panel.position            = Vector2(18, 18)
	panel.custom_minimum_size = Vector2(310, 150)
	layer.add_child(panel)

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


func _on_advance_pressed() -> void:
	simulation_controller.update()
	_refresh_view()


func _refresh_view() -> void:
	var snapshot: Dictionary   = simulation_controller.getSnapshot()
	tick_label.text            = "FRONTIER  ·  DAY %d" % int(snapshot["tick"])

	var lines := PackedStringArray()
	lines.append("SETTLERS")
	lines.append("")

	var alive_ids: Dictionary = {}
	for survivor: Dictionary in snapshot["survivors"]:
		var survivor_id: int = survivor["id"]
		var cell: Vector2    = survivor["position"]
		lines.append("Settler %d    Health %d    Food %d    Position (%d, %d)" % [
			survivor_id,
			survivor["health"],
			survivor["satiety"],
			int(cell.x),
			int(cell.y)
		])
		alive_ids[survivor_id] = true
		_update_survivor_visual(survivor_id, cell)

	for survivor_id: int in survivor_nodes.keys():
		if not alive_ids.has(survivor_id):
			survivor_nodes[survivor_id].queue_free()
			survivor_nodes.erase(survivor_id)

	if alive_ids.is_empty():
		lines.append("No survivors remain.")
	info_label.text = "\n".join(lines)


func _cell_to_scene(cell: Vector2) -> Vector3:
	var centered := (cell + Vector2(0.5, 0.5) - world_size * 0.5) * world_scale
	return Vector3(centered.x, 0.015 * world_scale, centered.y)


func _update_survivor_visual(survivor_id: int, cell: Vector2) -> void:
	if not survivor_nodes.has(survivor_id):
		var visual_root := Node3D.new()
		visual_root.name = "Survivor_%d" % survivor_id
		add_child(visual_root)

		# Soft contact shadow: keeps the character visually attached to the ground.
		var shadow  := MeshInstance3D.new()
		shadow.name  = "ContactShadow"
		shadow.scale = Vector3(world_scale * 0.85, 1.0, world_scale * 0.55)

		var shadow_mesh           := CylinderMesh.new()
		shadow_mesh.top_radius     = 0.34
		shadow_mesh.bottom_radius  = 0.34
		shadow_mesh.height         = 0.015
		shadow.mesh                = shadow_mesh

		var shadow_material 		  := StandardMaterial3D.new()
		shadow_material.shading_mode   = BaseMaterial3D.SHADING_MODE_UNSHADED
		shadow_material.albedo_color   = Color(0.035, 0.045, 0.025, 0.32)
		shadow_material.transparency   = BaseMaterial3D.TRANSPARENCY_ALPHA
		shadow_material.blend_mode     = BaseMaterial3D.BLEND_MODE_MIX
		shadow_material.no_depth_test  = false
		shadow.material_override = shadow_material
		shadow.position.y        = 0.012 * world_scale
		visual_root.add_child(shadow)

		var sprite := Sprite3D.new()
		sprite.name           = "Survivor_%d" % survivor_id
		sprite.texture        = survivor_texture
		sprite.pixel_size     = (world_scale * SURVIVOR_HEIGHT_IN_CELLS) / float(survivor_texture.get_height())
		sprite.billboard      = BaseMaterial3D.BILLBOARD_ENABLED
		sprite.shaded         = true
		sprite.alpha_cut      = SpriteBase3D.ALPHA_CUT_DISCARD
		sprite.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR
		sprite.position.y     = world_scale * SURVIVOR_HEIGHT_IN_CELLS * 0.4
		visual_root.add_child(sprite)
		survivor_nodes[survivor_id] = visual_root

	var visual: Node3D = survivor_nodes[survivor_id]
	visual.position    = _cell_to_scene(cell)

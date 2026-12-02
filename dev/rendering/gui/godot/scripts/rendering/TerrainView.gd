extends Node3D
## Draws the ground (one textured quad per cell) and the props standing on it.
##
## Cells of the same terrain share one MultiMesh, so the whole ground costs one
## draw call per terrain kind. What a terrain looks like comes from
## TerrainTheme; where things go comes from WorldLayout.

const TerrainTheme := preload("res://scripts/rendering/TerrainTheme.gd")
const WorldLayout  := preload("res://scripts/rendering/WorldLayout.gd")

const GROUND_OFFSET_IN_CELLS := -0.025
const BASE_OFFSET_IN_CELLS   := -0.06
const BASE_COLOR             := Color(0.16, 0.20, 0.13)


## terrain_map:   one terrain id per cell, row by row (index = y * width + x)
## terrain_names: terrain name for each id (index = id)
func build(
	layout: WorldLayout,
	world_config: Dictionary) -> void:

	_create_base(layout)

	var cells_by_terrain: Array = []
	for terrain_name: String in world_config["terrain_names"]:
		cells_by_terrain.append(PackedInt32Array())

	var terrain_map: PackedByteArray = world_config["terrain_map"]
	for cell_index in terrain_map.size():
		var terrain_id: int = terrain_map[cell_index]
		if terrain_id < cells_by_terrain.size():
			cells_by_terrain[terrain_id].append(cell_index)

	for terrain_id:int in world_config["terrain_names"].size():
		var terrain_name: String = world_config["terrain_names"][terrain_id]
		var cells: PackedInt32Array = cells_by_terrain[terrain_id]
		_create_ground(layout, terrain_name, cells)
		_create_props(layout, terrain_name, cells)


# A subtle base prevents tiny seams between independently batched cell meshes.
func _create_base(layout: WorldLayout) -> void:
	var base_mesh             := PlaneMesh.new()
	var base_material         := StandardMaterial3D.new()
	base_mesh.size             = layout.world_size * layout.cell_size
	base_material.albedo_color = BASE_COLOR
	base_material.roughness    = 1.0
	base_mesh.material         = base_material

	var base := MeshInstance3D.new()
	base.name       = "WorldBase"
	base.mesh       = base_mesh
	base.position.y = BASE_OFFSET_IN_CELLS * layout.cell_size
	add_child(base)


func _create_ground(layout: WorldLayout, terrain_name: String, cells: PackedInt32Array) -> void:
	if cells.is_empty():
		return

	var tile_mesh      := PlaneMesh.new()
	tile_mesh.size      = Vector2(layout.cell_size, layout.cell_size)
	tile_mesh.material  = _create_ground_material(terrain_name)

	var multi_mesh := MultiMesh.new()
	multi_mesh.transform_format = MultiMesh.TRANSFORM_3D
	multi_mesh.mesh             = tile_mesh
	multi_mesh.use_colors       = true
	multi_mesh.instance_count   = cells.size()

	for slot in cells.size():
		var cell_index: int = cells[slot]
		var centre: Vector2 = layout.cell_center(layout.index_to_cell(cell_index))

		# Random-looking but deterministic: a quarter turn and a slight tint
		# per cell help break up the repeated texture.
		var quarter_turns := (cell_index * 7) % 4
		var tile_basis    := Basis(Vector3.UP, deg_to_rad(90.0 * quarter_turns))
		var origin        := Vector3(centre.x, GROUND_OFFSET_IN_CELLS * layout.cell_size, centre.y)
		var variation     := 0.94 + float((cell_index * 37) % 13) / 100.0

		multi_mesh.set_instance_transform(slot, Transform3D(tile_basis, origin))
		multi_mesh.set_instance_color(slot, Color(variation, variation, variation, 1.0))

	var instance := MultiMeshInstance3D.new()
	instance.name      = terrain_name
	instance.multimesh = multi_mesh
	add_child(instance)


func _create_ground_material(terrain_name: String) -> StandardMaterial3D:
	var material := StandardMaterial3D.new()
	material.roughness                  = 1.0
	material.metallic                   = 0.0
	material.vertex_color_use_as_albedo = true

	if TerrainTheme.has_terrain(terrain_name):
		material.albedo_texture = load(TerrainTheme.get_texture_path(terrain_name))
		material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR
	else:
		push_warning("TerrainView: no visuals for terrain '%s' in TerrainTheme" % terrain_name)
		material.albedo_color = TerrainTheme.MISSING_COLOR

	return material


# Props are presentation only: the simulation still owns just the terrain type.
func _create_props(layout: WorldLayout, terrain_name: String, cells: PackedInt32Array) -> void:
	for prop: Dictionary in TerrainTheme.get_props(terrain_name):
		var texture: Texture2D = load(prop["texture"])
		var height_in_cells: float = prop["height_in_cells"]

		for cell_index: int in cells:
			if float((cell_index * 13) % 100) / 100.0 >= float(prop["density"]):
				continue

			var sprite := Sprite3D.new()
			sprite.name           = "Prop_%d" % cell_index
			sprite.texture        = texture
			sprite.pixel_size     = (layout.cell_size * height_in_cells) / float(texture.get_height())
			sprite.billboard      = BaseMaterial3D.BILLBOARD_ENABLED
			sprite.shaded         = true
			sprite.alpha_cut      = SpriteBase3D.ALPHA_CUT_DISCARD
			sprite.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR
			sprite.position       = layout.cell_position(layout.index_to_cell(cell_index), height_in_cells * 0.5)
			add_child(sprite)

extends Node3D
## Visual of one survivor: a billboard sprite with a soft contact shadow.
##
## Pure presentation. Call `show_at(cell)` with the position the simulation
## reports; nothing here ever decides where a survivor is.

const WorldLayout := preload("res://scripts/rendering/WorldLayout.gd")

const TEXTURE_PATH     := "res://assets/survivor.png"
const HEIGHT_IN_CELLS  := 1.25
const GROUND_OFFSET    := 0.015   # in cells, keeps the shadow above the ground quads
const SHADOW_COLOR     := Color(0.035, 0.045, 0.025, 0.32)

## Glide speed in cells per second. Keep it a bit above 1 / STEP_INTERVAL
## so the visual never lags behind the core.
@export var speed_cells_per_second := 10.0

var _layout: WorldLayout
var _goal:   Vector3
var _placed := false


func setup(layout: WorldLayout, survivor_id: int) -> void:
	_layout = layout
	name    = "Survivor_%d" % survivor_id
	_create_shadow()
	_create_sprite()


## Called with the cell the simulation reports. First call snaps, next ones glide.
func show_at(cell: Vector2) -> void:
	_goal = _layout.cell_position(cell, GROUND_OFFSET)
	if not _placed:
		position = _goal
		_placed  = true


func _process(delta: float) -> void:
	if _placed:
		position = position.move_toward(_goal, speed_cells_per_second * _layout.cell_size * delta)


# Soft contact shadow: keeps the character visually attached to the ground.
func _create_shadow() -> void:
	var shadow_mesh           := CylinderMesh.new()
	shadow_mesh.top_radius     = 0.34
	shadow_mesh.bottom_radius  = 0.34
	shadow_mesh.height         = 0.015

	var shadow_material            := StandardMaterial3D.new()
	shadow_material.shading_mode    = BaseMaterial3D.SHADING_MODE_UNSHADED
	shadow_material.albedo_color    = SHADOW_COLOR
	shadow_material.transparency    = BaseMaterial3D.TRANSPARENCY_ALPHA
	shadow_material.blend_mode      = BaseMaterial3D.BLEND_MODE_MIX
	shadow_material.no_depth_test   = false

	var shadow := MeshInstance3D.new()
	shadow.name              = "ContactShadow"
	shadow.mesh              = shadow_mesh
	shadow.scale             = Vector3(_layout.cell_size * 0.85, 1.0, _layout.cell_size * 0.55)
	shadow.material_override = shadow_material
	shadow.position.y        = 0.012 * _layout.cell_size
	add_child(shadow)


func _create_sprite() -> void:
	var texture: Texture2D = load(TEXTURE_PATH)

	var sprite := Sprite3D.new()
	sprite.name           = "Sprite"
	sprite.texture        = texture
	sprite.pixel_size     = (_layout.cell_size * HEIGHT_IN_CELLS) / float(texture.get_height())
	sprite.billboard      = BaseMaterial3D.BILLBOARD_ENABLED
	sprite.shaded         = true
	sprite.alpha_cut      = SpriteBase3D.ALPHA_CUT_DISCARD
	sprite.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR
	sprite.position.y     = _layout.cell_size * HEIGHT_IN_CELLS * 0.5
	add_child(sprite)

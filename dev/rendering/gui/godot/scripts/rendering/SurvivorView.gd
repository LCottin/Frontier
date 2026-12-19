extends Node3D
## Visual of one survivor: a billboard sprite with a soft contact shadow.
##
## Pure presentation. Nothing here ever decides where a survivor is.
## The simulation runs at a fixed tick rate, the screen at the frame rate:
## the view keeps the positions of the last two ticks and draws a point between
## them (`render(alpha)`). Speed on screen is therefore exactly the simulation's
## speed, in every direction, with no chasing and no accumulated lag.

const WorldLayout := preload("res://scripts/rendering/WorldLayout.gd")

const TEXTURE_PATH     := "res://assets/survivor.png"
const HEIGHT_IN_CELLS  := 1.25
const GROUND_OFFSET    := 0.015   # in cells, keeps the shadow above the ground quads
const SHADOW_COLOR     := Color(0.035, 0.045, 0.025, 0.32)

var _layout:   WorldLayout
var _previous: Vector3   # position after the tick before the last one
var _current:  Vector3   # position after the last tick
var _placed := false


func setup(layout: WorldLayout, survivor_id: int) -> void:
	_layout = layout
	name    = "Survivor_%d" % survivor_id
	_create_shadow()
	_create_sprite()


## Call once per simulation tick with the exact position the simulation reports
## (cells, an integer value being the centre of that cell). The first call snaps.
func push_state(cell: Vector2) -> void:
	var target := _layout.cell_position(cell, GROUND_OFFSET)
	if not _placed:
		_previous = target
		_current  = target
		position  = target
		_placed   = true
		return
	_previous = _current
	_current  = target


## Call every frame. `alpha` is the progress inside the current tick (0..1).
func render(alpha: float) -> void:
	if _placed:
		position = _previous.lerp(_current, clampf(alpha, 0.0, 1.0))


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

extends Camera3D

const TILT_DEG := 60.0                    # 90 = straight down. North is always up on screen.

@export var zoom_min_cells   := 8.0       # most zoomed in: cells visible from top to bottom
@export var follow_cells     := 16.0      # zoom used when following a target
@export var zoom_factor      := 1.15
@export var zoom_smoothing   := 12.0
@export var follow_smoothing := 8.0
@export var cam_height       := 20.0      # keep close to the scene: the sun's shadows are
										  # computed up to a distance from the camera

var _target:      Node3D
var _bounds       := Rect2()              # world rectangle on the XZ plane
var _cell_size    := 1.0
var _focus        := Vector2.ZERO         # ground point at the centre of the view
var _wanted_size  := 1.0


func _ready() -> void:
	projection       = Camera3D.PROJECTION_ORTHOGONAL
	keep_aspect      = Camera3D.KEEP_HEIGHT
	rotation_degrees = Vector3(-TILT_DEG, 0.0, 0.0)
	near             = 0.1
	far              = cam_height * 4.0
	make_current()
	_place()


## Call once, after the camera has been added to the scene tree.
func configure(world_rect: Rect2, cell_size: float) -> void:
	_bounds      = world_rect
	_cell_size   = cell_size
	_focus       = world_rect.get_center()
	_wanted_size = _max_size()
	size         = _wanted_size
	_place()


## Follows `node`. With null, the camera goes back to framing the world.
func follow(node: Node3D) -> void:
	_target = node
	if not _bounds.has_area():
		return
	_wanted_size = clampf(follow_cells * _cell_size, _min_size(), _max_size()) \
		if node != null else _max_size()


func _unhandled_input(event: InputEvent) -> void:
	if not _bounds.has_area():
		return
	if event is InputEventMouseButton and event.pressed:
		if event.button_index == MOUSE_BUTTON_WHEEL_UP:
			_wanted_size = maxf(_min_size(), _wanted_size / zoom_factor)
		elif event.button_index == MOUSE_BUTTON_WHEEL_DOWN:
			_wanted_size = minf(_max_size(), _wanted_size * zoom_factor)


func _process(delta: float) -> void:
	if not _bounds.has_area():
		return
	size = lerpf(size, _wanted_size, 1.0 - exp(-zoom_smoothing * delta))

	var goal := _bounds.get_center()
	if is_instance_valid(_target):
		goal = Vector2(_target.global_position.x, _target.global_position.z)

	_focus = _clamp_to_bounds(_focus.lerp(goal, 1.0 - exp(-follow_smoothing * delta)))
	_place()


# The camera sits south of the focus point, on the line of sight.
func _place() -> void:
	var back := cam_height / tan(deg_to_rad(TILT_DEG))   # 0 when top-down
	global_position = Vector3(_focus.x, cam_height, _focus.y + back)


# Ground area visible around the focus (half extents). Tilting stretches it vertically.
func _half_extents() -> Vector2:
	var half_h := size * 0.5 / sin(deg_to_rad(TILT_DEG))
	var half_w := size * 0.5 * get_viewport().get_visible_rect().size.aspect()
	return Vector2(half_w, half_h)


# Keeps the view inside the world. When the target is near an edge the camera
# stops and the survivor walks towards the edge of the screen.
func _clamp_to_bounds(p: Vector2) -> Vector2:
	var h := _half_extents()
	var c := _bounds.get_center()
	var x := c.x if _bounds.size.x <= h.x * 2.0 \
		else clampf(p.x, _bounds.position.x + h.x, _bounds.end.x - h.x)
	var y := c.y if _bounds.size.y <= h.y * 2.0 \
		else clampf(p.y, _bounds.position.y + h.y, _bounds.end.y - h.y)
	return Vector2(x, y)


func _min_size() -> float:
	return zoom_min_cells * _cell_size


# Largest size that still fits the whole world on screen.
func _max_size() -> float:
	var aspect := get_viewport().get_visible_rect().size.aspect()
	return minf(_bounds.size.y * sin(deg_to_rad(TILT_DEG)), _bounds.size.x / aspect)

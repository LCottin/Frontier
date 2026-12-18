extends RefCounted
## Converts between simulation cells and scene units.
##
## The simulation only knows cells (x, y). Everything that needs to put
## something on screen (terrain, survivors, props...) goes through this class,
## so the world's on-screen size or orientation is defined in a single place.

const PLATFORM_SIZE := 12.0   # on-screen size of the longest world side, in scene units

var world_size: Vector2 = Vector2.ONE   # in simulation cells
var cell_size: float    = 1.0           # size of one cell, in scene units


func _init(size_in_cells: Vector2 = Vector2.ONE) -> void:
	world_size = size_in_cells
	cell_size  = PLATFORM_SIZE / maxf(world_size.x, world_size.y)


## Centre of a cell on the ground plane, with the world centred on the origin.
func cell_center(cell: Vector2) -> Vector2:
	return (cell + Vector2(0.5, 0.5) - world_size * 0.5) * cell_size


## Ground rectangle covered by the world on the XZ plane (x -> x, y -> z).
func get_world_rect() -> Rect2:
	var size := world_size * cell_size
	return Rect2(-size * 0.5, size)


## Same point as a 3D position; `height_in_cells` raises it above the ground.
func cell_position(cell: Vector2, height_in_cells: float = 0.0) -> Vector3:
	var centre := cell_center(cell)
	return Vector3(centre.x, height_in_cells * cell_size, centre.y)


## Cell (x, y) of an index in a row-by-row array (index = y * width + x).
@warning_ignore("integer_division")
func index_to_cell(index: int) -> Vector2:
	var width := int(world_size.x)
	return Vector2(index % width, index / width)

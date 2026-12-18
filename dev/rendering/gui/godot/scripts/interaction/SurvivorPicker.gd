extends RefCounted
## Finds the survivor under the mouse by comparing screen-space distances.

const WorldLayout  := preload("res://scripts/rendering/WorldLayout.gd")
const SurvivorView := preload("res://scripts/rendering/SurvivorView.gd")

const MIN_RADIUS_PX := 14.0   # keeps tiny sprites clickable


## Returns the id of the closest survivor under `mouse_pos`, or -1.
func pick(camera: Camera3D, layout: WorldLayout, mouse_pos: Vector2, survivors: Array) -> int:
	var best_id   := -1
	var best_dist := INF

	for survivor: Dictionary in survivors:
		var cell: Vector2  = survivor["precise_position"]
		var centre        := layout.cell_position(cell, SurvivorView.HEIGHT_IN_CELLS * 0.5)

		if camera.is_position_behind(centre):
			continue

		var centre_px := camera.unproject_position(centre)
		var top_px    := camera.unproject_position(layout.cell_position(cell, SurvivorView.HEIGHT_IN_CELLS))
		var radius    := maxf(MIN_RADIUS_PX, centre_px.distance_to(top_px))

		var distance := centre_px.distance_to(mouse_pos)
		if distance <= radius and distance < best_dist:
			best_dist = distance
			best_id   = survivor["id"]

	return best_id

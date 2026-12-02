extends RefCounted
## How each terrain looks. This is the ONE place to edit to change or add art.
##
## Keys are the terrain names exposed by the C++ core (terrain::terrain_info),
## so the visuals do not depend on the numeric order of the Terrain enum.
##
## Per terrain:
##   "texture": ground texture of a cell (required)
##   "props":   optional list of decorations placed on some cells, each with
##                "texture":         sprite texture
##                "density":         share of the cells that get one (0.0 - 1.0)
##                "height_in_cells": sprite height, in cells
##
## To add a terrain: add it in Terrain.hpp, then add its entry here.
## A terrain missing from this table is drawn flat magenta so it cannot go unnoticed.
## (assets/path.png is ready for a future PATH terrain.)

const TERRAINS := {
	"Grass": {
		"texture": "res://assets/grass.png",
	},
	"Water": {
		"texture": "res://assets/water.png",
	},
	"Forest": {
		"texture": "res://assets/forest.png",
		"props": [
			{
				"texture":         "res://assets/pine.png",
				"density":         0.30,
				"height_in_cells": 1.35,
			},
		],
	},
}

const MISSING_COLOR := Color(1.0, 0.0, 1.0)


static func has_terrain(terrain_name: String) -> bool:
	return TERRAINS.has(terrain_name)


static func get_texture_path(terrain_name: String) -> String:
	return TERRAINS[terrain_name]["texture"] if TERRAINS.has(terrain_name) else ""


static func get_props(terrain_name: String) -> Array:
	return TERRAINS[terrain_name].get("props", []) if TERRAINS.has(terrain_name) else []

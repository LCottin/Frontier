extends Node3D
## Sky, ambient light and sun. Tweak the mood of the whole scene here.


func _ready() -> void:
	var sky_environment                 := Environment.new()
	sky_environment.background_mode      = Environment.BG_SKY
	sky_environment.sky                  = Sky.new()
	sky_environment.sky.sky_material     = ProceduralSkyMaterial.new()
	sky_environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	sky_environment.ambient_light_color  = Color(0.72, 0.78, 0.83)
	sky_environment.ambient_light_energy = 0.65
	sky_environment.tonemap_mode         = Environment.TONE_MAPPER_FILMIC
	sky_environment.tonemap_exposure     = 1.05

	var world_environment         := WorldEnvironment.new()
	world_environment.environment  = sky_environment
	add_child(world_environment)

	var sun := DirectionalLight3D.new()
	sun.rotation_degrees                = Vector3(-48.0, -32.0, 0.0)
	sun.light_energy                    = 1.25
	sun.light_color                     = Color(1.0, 0.91, 0.76)
	sun.shadow_enabled                  = true
	sun.directional_shadow_max_distance = 30.0
	sun.directional_shadow_mode         = DirectionalLight3D.SHADOW_PARALLEL_4_SPLITS
	add_child(sun)

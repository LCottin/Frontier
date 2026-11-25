add_subdirectory(core)
add_subdirectory(rendering)

if(NOT BUILD_GODOT_RENDERING AND BUILD_APPLICATION)
    add_subdirectory(applications)
endif()

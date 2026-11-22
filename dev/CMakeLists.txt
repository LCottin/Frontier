add_subdirectory(core)
add_subdirectory(rendering)

if(BUILD_GODOT_RENDERING)
    include(FetchContent)

    FetchContent_Declare(
        godot_cpp
        GIT_REPOSITORY https://github.com/godotengine/godot-cpp.git
        GIT_TAG godot-4.4-stable
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(godot_cpp)
else()
    if(BUILD_APPLICATION)
        add_subdirectory(applications)
    endif()
endif()

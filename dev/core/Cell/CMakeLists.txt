set(CMP_NAME "Cell")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/Cell_add_resource.cpp
    ${CMP_PATH}/src/Cell_get_resource_quantity.cpp
    ${CMP_PATH}/src/Cell_get_terrain.cpp
    ${CMP_PATH}/src/Cell_has_resources.cpp
    ${CMP_PATH}/src/Cell_take_resource.cpp
    ${CMP_PATH}/src/Cell.cpp
)

# Include directories of the library
set(CMP_INC
    ${CMP_PATH}/inc
)

# Create the library target
add_library(${CMP_NAME}
    STATIC
        ${CMP_SRC}
)

# Specify include directories for the library target
target_include_directories(${CMP_NAME}
    PUBLIC
        ${CMP_INC}
)

# Link libraries for the library target
target_link_libraries(${CMP_NAME}
    PUBLIC
        Terrain
        Resource
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()

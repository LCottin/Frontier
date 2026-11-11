set(CMP_NAME "NeedsSystem")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Source files of the library
set(CMP_SRC
    ${CMP_PATH}/src/NeedsSystem_on_survivor_created.cpp
    ${CMP_PATH}/src/NeedsSystem_on_survivor_removed.cpp
    ${CMP_PATH}/src/NeedsSystem_update.cpp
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
        Survivor
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()

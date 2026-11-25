set(CMP_NAME "Resource")
set(CMP_PATH ${CMAKE_CURRENT_SOURCE_DIR})

# Include directories of the library
set(CMP_INC
    ${CMP_PATH}/inc
)

# Create the library target
add_library(${CMP_NAME}
    INTERFACE
)

# Specify include directories for the library target
target_include_directories(${CMP_NAME}
    INTERFACE
        ${CMP_INC}
)

if (BUILD_UNIT_TESTS)
    add_subdirectory(tests)
endif()

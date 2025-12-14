cmake_minimum_required(VERSION 3.10)
project(PianoEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

# Add executable
add_executable(piano_editor piano_editor.cpp)

# Link SDL2
target_link_libraries(piano_editor ${SDL2_LIBRARIES})

# Set output directory
set_target_properties(piano_editor PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

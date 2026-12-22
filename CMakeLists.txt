cmake_minimum_required(VERSION 3.16)
project(QuickMachineX VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Recommended for better diagnostics
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Options
option(QM_BUILD_TESTS "Build unit tests" OFF)
option(QM_USE_QT "Enable Qt frontend" OFF)

# Main library (core logic)
add_library(qmx_core
    src/core/material.cpp
    src/core/angle.cpp
    src/core/point_vector.cpp
    src/core/femm_point.cpp
    src/core/femm_arc_line.cpp
    src/core/femm_block.cpp
    src/core/femm_circuit.cpp    
 // src/core/geometry.cpp
    # Add more source files as they are ported
)

target_include_directories(qmx_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Optional: Qt frontend (enable later with -DQM_USE_QT=ON)
if(QM_USE_QT)
    find_package(Qt6 COMPONENTS Core Widgets REQUIRED)
    # Add UI sources and linking here when ready
endif()

# Simple executable placeholder
add_executable(qmx_cli
    src/main.cpp
)

target_link_libraries(qmx_cli PRIVATE qmx_core)

# Install rules (optional)
install(TARGETS qmx_cli DESTINATION bin)

if(QM_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

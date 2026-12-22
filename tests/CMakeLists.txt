include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.2
)

FetchContent_MakeAvailable(Catch2)

add_executable(qmx_tests
    test_point.cpp
    test_angle.cpp
    test_point_vector.cpp
    test_material.cpp
    test_femm_point.cpp
    test_femm_block.cpp
    test_femm_arc_line.cpp
    test_femm_circuit.cpp
)

target_link_libraries(qmx_tests
    PRIVATE
        qmx_core
        Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(qmx_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)


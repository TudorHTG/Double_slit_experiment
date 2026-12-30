cmake_minimum_required(VERSION 3.20)
project(Double_slit_experiment C)

set(CMAKE_C_STANDARD 99)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
)
FetchContent_MakeAvailable(raylib)

add_executable(double_slit_experiment
        src/ui/main.c
        src/ui/gui.c
        src/domain/vector.c
        src/domain/matrix.c
        src/service/validator.c
        src/service/simulation.c
)

target_include_directories(double_slit_experiment PRIVATE
        src/domain
        src/service
        src/ui
)

target_link_libraries(double_slit_experiment PRIVATE raylib m)

add_executable(run_tests
        tests/unity/unity.c
        tests/unit/test_main.c
        tests/unit/test_vector.c
        tests/unit/test_matrix.c
        tests/integration/test_integration.c
        src/domain/vector.c
        src/domain/matrix.c
        src/service/validator.c
        src/service/simulation.c
)

target_include_directories(run_tests PRIVATE
        tests/unity
        src/domain
        src/service
)

target_compile_definitions(run_tests PRIVATE UNITY_INCLUDE_DOUBLE)
target_link_libraries(run_tests PRIVATE m)

if(CMAKE_C_COMPILER_ID MATCHES "GNU")
    target_compile_options(run_tests PRIVATE --coverage)
    target_link_options(run_tests PRIVATE --coverage)
endif()
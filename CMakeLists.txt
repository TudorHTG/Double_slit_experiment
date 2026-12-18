cmake_minimum_required(VERSION 3.20)
project(Double_slit_experiment C)

set(CMAKE_C_STANDARD 99)

#main app
add_executable(double_slit_experiment
        src/ui/main.c
        src/ui/console_ui.c
        src/domain/vector.c
        src/domain/matrix.c
        src/service/validator.h
        src/service/validator.c
        tests/unity/unity.h
        src/service/simulation.h
        src/service/simulation.c

)
target_include_directories(double_slit_experiment PRIVATE
        src/domain
        src/service
        src/ui
)
if(NOT MSVC)
    target_link_libraries(double_slit_experiment PRIVATE m)
endif()

# Test runner
add_executable(run_tests
        tests/unity/unity.c
        tests/unit/test_main.c
        tests/unit/test_vector.c
        tests/unit/test_matrix.c
        src/domain/vector.c
        src/domain/matrix.c
        src/service/validator.c
        src/service/simulation.c
        tests/integration/test_integration.c

)
target_include_directories(run_tests PRIVATE
        tests/unity
        src/domain
        src/service
)
target_compile_definitions(run_tests PRIVATE UNITY_INCLUDE_DOUBLE)
if(NOT MSVC)
    target_link_libraries(run_tests PRIVATE m)
endif()
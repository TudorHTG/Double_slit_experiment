cmake_minimum_required(VERSION 3.16)
project(Double_slit_experiment C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(double_slit_experiment
        src/ui/main.c
        src/ui/console_ui.c
        src/domain/vector.c
        src/domain/matrix.h
        src/domain/matrix.c
)

target_include_directories(double_slit_experiment PRIVATE
        src/domain
        src/ui
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang" AND (UNIX OR MINGW))
    target_link_libraries(double_slit_experiment PRIVATE m)
endif()

if(MSVC)
    target_compile_options(double_slit_experiment PRIVATE /W4)
else()
    target_compile_options(double_slit_experiment PRIVATE -Wall -Wextra)
endif()

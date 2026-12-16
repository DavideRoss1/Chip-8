cmake_minimum_required(VERSION 3.16)
project(chip8 LANGUAGES C)

# Standard C (C11 senza estensioni proprietarie)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Genera compile_commands.json per VS Code (IntelliSense / clangd)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Dipendenze ---
find_package(SDL2 REQUIRED)

# --- 1. Libreria Core (logica pura, senza SDL2) ---
add_library(chip8_core STATIC
    src/chip8.c
)
target_include_directories(chip8_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# --- 2. Eseguibile principale (Core + Platform/SDL2 + main) ---
add_executable(chip8
    src/main.c
    src/platform.c
)
target_link_libraries(chip8 PRIVATE
    chip8_core
    SDL2::SDL2
)
# Su Windows/MinGW può servire SDL2main per gestire il punto d'ingresso
if(TARGET SDL2::SDL2main)
    target_link_libraries(chip8 PRIVATE SDL2::SDL2main)
endif()

# --- 3. Flag di compilazione (cross-platform) ---
if(MSVC)
    set(PROJECT_WARNINGS /W4)
else()
    set(PROJECT_WARNINGS -Wall -Wextra -Wpedantic)
endif()

target_compile_options(chip8_core PRIVATE ${PROJECT_WARNINGS})
target_compile_options(chip8 PRIVATE ${PROJECT_WARNINGS})

# --- 4. Test con CTest ---
enable_testing()

add_executable(test_chip8
    tests/test_chip8.c
)
target_link_libraries(test_chip8 PRIVATE
    chip8_core
)
target_compile_options(test_chip8 PRIVATE ${PROJECT_WARNINGS})

add_test(NAME chip8_test COMMAND test_chip8 WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
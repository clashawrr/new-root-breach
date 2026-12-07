cmake_minimum_required(VERSION 3.16)
project(root_breach C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(root_breach
    src/main.c
    src/mainmenu.c
    src/boot.c
    src/terminal.c
    src/newlayer3.c
    src/sudoterminal.c
    src/animations.c
    src/layer2.c
)

if(MSVC)
    target_compile_options(root_breach PRIVATE /W4)
else()
    target_compile_options(root_breach PRIVATE -Wall -Wextra -Wpedantic)
endif()
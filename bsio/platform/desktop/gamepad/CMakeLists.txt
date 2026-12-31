
project(bsio_desktop_gamepad)

find_package(fmt)
find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)

add_library(sdl_gamepad STATIC gamepad_desktop.cpp)
target_compile_options(sdl_gamepad PUBLIC -O3)
target_link_options(sdl_gamepad PUBLIC -flto)
target_include_directories(sdl_gamepad PRIVATE bsio_includes)
target_link_libraries(sdl_gamepad PUBLIC bsio_includes ${SDL2_LIBRARIES} fmt)
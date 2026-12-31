
find_package(fmt)
find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)

add_library(sdl_screen STATIC screen_impl.cpp sdl_screen_impl.cpp)

target_link_libraries(sdl_screen PRIVATE ${SDL2_LIBRARIES} fmt bsio_includes)

# here we define the capabilities of our SPI screen
target_compile_definitions(sdl_screen PUBLIC 
    -DMAX_SUPPORTED_BPP=16
)
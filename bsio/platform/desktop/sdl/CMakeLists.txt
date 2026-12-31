# platform-specific stuff for the Desktop

find_package(fmt)
find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)

add_library(sdl_engine STATIC sdl_engine.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE ${SDL2_LIBRARIES} fmt bsio_includes)

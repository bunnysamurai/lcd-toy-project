# platform-specific stuff for the Desktop

find_package(fmt)
find_package(SDL2 REQUIRED CONFIG REQUIRED COMPONENTS SDL2)

add_library(bsio_platform STATIC platform.cpp rng_impl.cpp)

target_link_libraries(bsio_platform PRIVATE ${SDL2_LIBRARIES} fmt::fmt)
target_link_libraries(bsio_platform PUBLIC bsio_includes bsio_utils)
target_include_directories(bsio_platform PUBLIC ${CMAKE_CURRENT_LIST_DIR})
target_compile_definitions(bsio_platform PUBLIC -DPLATFORM_DESKTOP)

add_subdirectory(sdl)
target_link_libraries(bsio_platform PUBLIC sdl_engine)

add_subdirectory(gamepad)
target_link_libraries(bsio_platform PUBLIC sdl_gamepad)

add_subdirectory(screen)
target_link_libraries(bsio_platform PUBLIC sdl_screen)

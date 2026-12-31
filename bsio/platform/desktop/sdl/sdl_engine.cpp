#include "sdl_engine.hpp"

#include <chrono>
#include <future>
#include <memory>
#include <stdexcept>
#include <thread>

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>

#include <fmt/core.h>
#include <fmt/format.h>

#include "../../../../src/common/time_utils.hpp"
#include "../screen/sdl_defs.hpp"
#include "../screen/sdl_screen_impl.hpp"
#include "../time.hpp"

namespace desktop
{

void sdl_engine::window_deleter::operator()(SDL_Window *window)
{
    SDL_DestroyWindow(window);
}

sdl_engine::sdl_engine(screen::frame_buffer<> buffer, gamepad_handler_fn handler)
    : surface_buffer{buffer}, gamepad_handler{handler}
{
    init_sdl();
    init_window();
    init_my_screen();
}

sdl_engine::~sdl_engine()
{
    if (screen_thread.joinable())
    {
        sdl_engine_is_alive = false;
        screen_thread.join();
    }
    SDL_Quit();
}

int sdl_engine::run()
{
    SDL_Event event{};
    bool quit{false};
    embp::timer<bsio::platform::steady_clock> render_timer{bsio::platform::steady_clock::time_diff_t{33333}};
    while (!quit)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                quit = true;
                break;
            }
            gamepad_handler(event);
        }
        if (render_timer.elapsed())
        {
            myscreen->render();
            render_timer.reset();
        }
    }
    sdl_engine_is_alive = false;
    return 0;
}

screen::sdl_screen_impl &sdl_engine::get_ref_to_screen()
{
    return *myscreen;
}
const screen::sdl_screen_impl &sdl_engine::get_ref_to_screen() const
{
    return *myscreen;
}

void sdl_engine::init_sdl()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        throw std::runtime_error(fmt::format("Could not initialize SDL: {}", SDL_GetError()));
    }
}

void sdl_engine::init_window()
{
    /* clang-format off */
    printf("creating window {%u x %u}...\n", surface_buffer.width, surface_buffer.height);
    window = std::unique_ptr<SDL_Window, window_deleter>(
        SDL_CreateWindow(
            "sdl_engine", 
            SDL_WINDOWPOS_UNDEFINED, 
            SDL_WINDOWPOS_UNDEFINED,
            surface_buffer.width,
            surface_buffer.height,
            SDL_WINDOW_SHOWN
        ));
    /* clang-format on */
    if (window == nullptr)
    {
        throw std::runtime_error(fmt::format("Could not create window: {}", SDL_GetError()));
    }
    printf("window created!\n");
}

void sdl_engine::init_my_screen()
{
    const screen::frame_buffer<const uint8_t> const_surface_buffer{
        .buffer = surface_buffer.buffer,
        .width = surface_buffer.width,
        .height = surface_buffer.height,
        .format = surface_buffer.format,
    };

    /* something about when variable myscreen gets assigned, the std::vector buffer in the temporary clears... */
    myscreen = std::make_unique<screen::sdl_screen_impl>(screen::sdl_screen_impl::config{
        .buffer = const_surface_buffer,
        .window = window.get(),
    });
    myscreen->reconfigure(myscreen->read_config()); /* TODO ugh... why??  Lifetime tracking is hard in C++ */
    myscreen->render();
}

} // namespace desktop
#include <future>
#include <memory>
#include <thread>

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>

#include <fmt/core.h>
#include <fmt/format.h>

#include "../screen/sdl_defs.hpp"
#include "../screen/sdl_screen_impl.hpp"

namespace desktop
{

/* top class for this whole silly thing

    Okay, so what's the design here?

    For all the games of the mevenboy, the bsio interface provides ways
    of directly maninpulating the framebuffer stored in RAM, as well as
    drawing simple shapes and blitting in tile data to said RAM buffer.
    bsio also allows its users to ask for the current state of the gamepad.
    After that, it's all up to the lower-level details to figure out how
    to report the gamepad state accurately and in a timely manner, as well
    as actually display what's in the RAM buffer to the physical screen
    in a timely manner.

    The RP2040 hardware accomplishes this via two concurrent "threads", basically:
    a timer that polls the current state of the gamepad's GPIOs and a DMA/PIO
    machine that is copying the framebuffer to the physical display.

    For the desktop, I don't see why we can't do something similar... we will
    have two threads running in the background.  Thread #1 will run the SDL
    event loop, forwarding any events other than QUIT to the gamepad handler.
    Thread #2 will call render on the sdl_screen_impl at a regular cadence, as
    long as it is allowed (see bsio::screen::pause_screen for a hint on how that's
    done).
*/
class sdl_engine
{
  private:
    class window_deleter
    {
      public:
        void operator()(SDL_Window *window);
    };

  public:
    using gamepad_handler_fn = void (*)(const SDL_Event &);

    sdl_engine(screen::frame_buffer<> buffer, gamepad_handler_fn handler);

    sdl_engine(const sdl_engine &) = delete;
    sdl_engine(sdl_engine &&) = delete;
    sdl_engine &operator=(const sdl_engine &) = delete;
    sdl_engine &operator=(sdl_engine &&) = delete;

    ~sdl_engine();

    int run();

    screen::sdl_screen_impl &get_ref_to_screen();
    const screen::sdl_screen_impl &get_ref_to_screen() const;

  private:
    std::unique_ptr<SDL_Window, window_deleter> window;
    SDL_Surface *screen_surface;
    std::unique_ptr<screen::sdl_screen_impl> myscreen;
    screen::frame_buffer<> surface_buffer;
    gamepad_handler_fn gamepad_handler;
    std::atomic_bool sdl_engine_is_alive{true};
    std::thread screen_thread;
    std::atomic_bool is_init{false};

    void init_sdl();
    void init_window();
    void init_my_screen();
};

} // namespace desktop
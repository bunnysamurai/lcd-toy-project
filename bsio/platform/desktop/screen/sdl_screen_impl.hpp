#ifndef SDL_SCREEN_IMPL_HPP
#define SDL_SCREEN_IMPL_HPP

#include <memory>
#include <mutex>
#include <vector>

#include <fmt/format.h>

#include "sdl_defs.hpp"

#include <SDL2/SDL.h>
// #include <SDL2/SDL_events.h>
// #include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
// #include <SDL2/SDL_video.h>

namespace desktop::screen
{

/* this class is given a reference to a framebuffer of a particular format and shape
   The class provides one method, which when called causes this frame buffer to appear
   on a screen... whatever that might mean.

   For my case, it means the SDL framework gets invoked.

*/
class sdl_screen_impl
{
  private:
    class surface_deleter
    {
      public:
        void operator()(SDL_Surface *surface);
    };

  public:
    struct config
    {
        frame_buffer<const uint8_t> buffer; /* our input is read-only.  we need to copy it if we need to modify*/
        SDL_Window *window;
    };

    sdl_screen_impl(config cfg);

    void render();

    void inhibit_render(bool);

    [[nodiscard]] config read_config();

    void reconfigure(config cfg);

  private:
    config m_cfg;
    SDL_Surface *m_screen_surface;
    std::unique_ptr<SDL_Surface, surface_deleter> m_scratch_surface;
    std::vector<uint8_t> m_scratch_buffer;
    std::mutex mutable m_mut_inhibit;
    bool m_inhibit{false};

    [[nodiscard]] std::unique_ptr<SDL_Surface, surface_deleter> create_surface();
};

}; // namespace desktop::screen

#endif
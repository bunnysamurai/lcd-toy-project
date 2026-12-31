#include "sdl_screen_impl.hpp"

#include <cstddef>
#include <cstring>
#include <format>
#include <iostream>
#include <mutex>
#include <stdexcept>

namespace desktop::screen
{

void sdl_screen_impl::surface_deleter::operator()(SDL_Surface *surface)
{
    SDL_FreeSurface(surface);
}

/* this class is given a reference to a framebuffer of a particular format and shape
   The class provides one method, which when called causes this frame buffer to appear
   on a screen... whatever that might mean.

   For my case, it means the SDL framework gets invoked.

*/
sdl_screen_impl::sdl_screen_impl(config cfg)
    : m_cfg{cfg}, m_screen_surface{SDL_GetWindowSurface(cfg.window)}, m_scratch_surface{create_surface()}
{
}

void sdl_screen_impl::render()
{
    std::lock_guard<std::mutex> lck{m_mut_inhibit};
    if (!m_inhibit && std::size(m_scratch_buffer) >=
                          compute_buffer_size(m_cfg.buffer.width, m_cfg.buffer.height, m_cfg.buffer.format))
    {

        /* copy read-only buffer to working buffer */
        if (m_cfg.buffer.format == pix_format::GREY1)
        {
            /* expand to RGB888 */
            for (size_t idx = 0; idx < m_cfg.buffer.width * m_cfg.buffer.height / 8; ++idx)
            {
                const auto eightbpp = m_cfg.buffer.buffer[idx];
                for (size_t xx = 0; xx < 8; ++xx)
                {
                    const auto iidx{(idx * 8 + xx) * 3};
                    const auto val{((eightbpp >> xx) & 0b1) * 255};
                    m_scratch_buffer[iidx] = val;
                    m_scratch_buffer[iidx + 1] = val;
                    m_scratch_buffer[iidx + 2] = val;
                }
            }
        }
        else
        {
            std::memcpy(std::data(m_scratch_buffer), std::data(m_cfg.buffer.buffer),
                        compute_buffer_size(m_cfg.buffer.width, m_cfg.buffer.height, m_cfg.buffer.format));
        }

        /* set working buffer to the actual screen surface*/
        m_screen_surface = SDL_GetWindowSurface(m_cfg.window);
        if (m_screen_surface == nullptr)
        {
            throw std::runtime_error(std::format("SDL_GetWindowSurface error: {}\n", SDL_GetError()));
        }
        const int errcode{SDL_BlitSurface(m_scratch_surface.get(), nullptr, m_screen_surface, nullptr)};
        if (errcode)
        {
            throw std::runtime_error(std::format("SDL_BlitSurface error: {}\n", SDL_GetError()));
        }
        const int aerr{SDL_UpdateWindowSurface(m_cfg.window)};
        if (aerr)
        {
            throw std::runtime_error(std::format("SDL_UpdateWindowSurface error: {}\n", SDL_GetError()));
        }
    }
}

void sdl_screen_impl::inhibit_render(bool value)
{
    {
        std::lock_guard<std::mutex> lck{m_mut_inhibit};
        m_inhibit = value;
    }
    if (!m_inhibit)
    {
        render();
    }
}

sdl_screen_impl::config sdl_screen_impl::read_config()
{
    return m_cfg;
}

void sdl_screen_impl::reconfigure(config cfg)
{
    inhibit_render(true);
    m_cfg = cfg;
    m_scratch_surface = create_surface();
    inhibit_render(false);
}

[[nodiscard]] std::unique_ptr<SDL_Surface, sdl_screen_impl::surface_deleter> sdl_screen_impl::create_surface()
{
    /* resize the working buffer to fit the incoming */
    m_scratch_buffer.resize(compute_buffer_size(m_cfg.buffer.width, m_cfg.buffer.height, m_cfg.buffer.format));
    printf("resized scratch buffer is now = %zu\n", std::size(m_scratch_buffer));

    /* clang-format off */
    std::unique_ptr<SDL_Surface, surface_deleter> result { std::unique_ptr<SDL_Surface, surface_deleter>{
        SDL_CreateRGBSurfaceFrom(
            std::data(m_scratch_buffer), 
            // std::data(m_cfg.buffer.buffer),
            m_cfg.buffer.width, 
            m_cfg.buffer.height, 
            to_bitdepth(m_cfg.buffer.format),
            to_pitch(m_cfg.buffer.format, m_cfg.buffer.width), 
            get_mask(m_cfg.buffer.format, primary_color::RED),
            get_mask(m_cfg.buffer.format, primary_color::GREEN), 
            get_mask(m_cfg.buffer.format, primary_color::BLUE), 
            0   /* TODO there might be an alpha channel at some point, 
                    but the mevenboy renderers don't support it at the 
                    moment so we are leaving it unhandled
                */
        )
    }};
    /* clang-format on */

    if (result == nullptr)
    {
        throw std::runtime_error(fmt::format("Failed to create scratch surface: {}", SDL_GetError()));
    }

    return std::move(result);
}

} // namespace desktop::screen

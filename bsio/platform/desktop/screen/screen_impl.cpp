#include "screen/screen.hpp"

#include <span>

#include "../sdl/sdl_engine.hpp"

#include "platform/platform.hpp"
#include "sdl_defs.hpp"
#include "sdl_screen_impl.hpp"

namespace screen_impl
{

/* STATIC */
namespace
{
const uint8_t *g_read_only_video_buf;
screen::Format g_current_format;
screen::Dimensions g_vsize;
screen::Position g_topleft;
std::array<screen::Clut, 256> g_lut;
desktop::screen::sdl_screen_impl *g_sdl_screen;

[[nodiscard]] constexpr desktop::screen::pix_format to_pix_fmt(screen::Format fmt) noexcept
{
    switch (fmt)
    {
    case screen::Format::GREY1:
        return desktop::screen::pix_format::GREY1;
    case screen::Format::GREY2:
        return desktop::screen::pix_format::GREY2;
    case screen::Format::GREY4:
        return desktop::screen::pix_format::GREY4;
    case screen::Format::RGB565_LUT4:
        return desktop::screen::pix_format::RGB565_LUT4;
    case screen::Format::RGB565_LUT8:
        return desktop::screen::pix_format::RGB565_LUT8;
    case screen::Format::RGB565:
        return desktop::screen::pix_format::RGB565;
    }
    return desktop::screen::pix_format::GREY1;
}

/* convert to screen impl's formats */
} // namespace

/* PUBLIC */
[[nodiscard]] bool init(const uint8_t *video_buf, screen::Position virtual_topleft, screen::Dimensions virtual_size,
                        screen::Format format) noexcept
{
    if (!g_sdl_screen)
    {
        return false;
    }
    g_read_only_video_buf = video_buf;
    g_current_format = format;
    g_vsize = virtual_size;
    g_topleft = virtual_topleft;

    const auto buflen{
        desktop::screen::compute_buffer_size(g_vsize.width, g_vsize.height, to_pix_fmt(g_current_format))};

    printf("buflen init = %u\n", buflen);
    auto config{g_sdl_screen->read_config()};

    config.buffer.buffer = std::span(g_read_only_video_buf, buflen);
    config.buffer.width = g_vsize.width;
    config.buffer.height = g_vsize.height;
    config.buffer.format = to_pix_fmt(g_current_format);

    g_sdl_screen->reconfigure(config);

    return true;
}

void init_clut(const screen::Clut *color_lut, uint32_t length) noexcept
{
    for (size_t idx = 0; idx < std::min(size_t{length}, std::size(g_lut)); ++idx)
    {
        g_lut[idx] = color_lut[idx];
    }
}

[[nodiscard]] const uint8_t *get_video_buffer() noexcept
{
    return g_read_only_video_buf;
}

void set_video_buffer(const uint8_t *buffer) noexcept
{
    g_read_only_video_buf = buffer;
}

[[nodiscard]] screen::Format get_format() noexcept
{
    return g_current_format;
}

void set_format(screen::Format format) noexcept
{
    g_current_format = format;

    if (g_sdl_screen)
    {
        desktop::screen::sdl_screen_impl::config cfg = g_sdl_screen->read_config();
        cfg.buffer.format = to_pix_fmt(g_current_format);
        g_sdl_screen->reconfigure(cfg);
    }
}

[[nodiscard]] screen::Dimensions get_virtual_screen_size() noexcept
{
    return g_vsize;
}

void set_virtual_screen_size(screen::Position new_topleft, screen::Dimensions new_size) noexcept
{
    g_topleft = new_topleft;
    get_virtual_screen_size() = new_size;
}

[[nodiscard]] bool get_touch_report(screen::TouchReport &out) noexcept
{
    /* always unsupported */
    return false;
}

/**
    @brief Disable updates to the screen.  Useful when there's no double-buffering.
 */
void pause_screen() noexcept
{
    if (g_sdl_screen)
    {
        g_sdl_screen->inhibit_render(true);
    }
}

/**
    @brief Resume updates to the screen.  Useful when there's no double-buffering.
 */
void resume_screen() noexcept
{
    if (g_sdl_screen)
    {
        g_sdl_screen->inhibit_render(false);
    }
}

void register_sdl_screen(desktop::screen::sdl_screen_impl &impl)
{
    /* we do not own this, but we will use it? */
    g_sdl_screen = &impl;
}

} // namespace screen_impl
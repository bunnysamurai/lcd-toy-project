#if !defined(SCREEN_IMPL_H)
#define SCREEN_IMPL_H

#include <cstdint>

#include "screen/screen_def.h"

#include "sdl_screen_impl.hpp"

namespace screen_impl
{

[[nodiscard]] bool init(const uint8_t *video_buf, screen::Position virtual_topleft, screen::Dimensions virtual_size,
                        screen::Format format) noexcept;

void init_clut(const screen::Clut *color_lut, uint32_t length) noexcept;

[[nodiscard]] const uint8_t *get_video_buffer() noexcept;

void set_video_buffer(const uint8_t *buffer) noexcept;

[[nodiscard]] screen::Format get_format() noexcept;

void set_format(screen::Format) noexcept;

[[nodiscard]] screen::Dimensions get_virtual_screen_size() noexcept;

void set_virtual_screen_size(screen::Position new_topleft, screen::Dimensions new_size) noexcept;

[[nodiscard]] bool get_touch_report(screen::TouchReport &out) noexcept;

/**
    @brief Disable updates to the screen.  Useful when there's no double-buffering.
 */
void pause_screen() noexcept;

/**
    @brief Resume updates to the screen.  Useful when there's no double-buffering.
 */
void resume_screen() noexcept;

/**
    @brief Register an SDL screen impl.  This call REQUIRED before any other API calls.  YOU are resposible for keeping this object alive.
 */
void register_sdl_screen(desktop::screen::sdl_screen_impl &impl);

} // namespace screen_impl
#endif
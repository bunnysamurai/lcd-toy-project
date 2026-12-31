#ifndef SDL_DEFS_HPP
#define SDL_DEFS_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

#include <SDL2/SDL_pixels.h>

namespace desktop::screen
{

enum struct primary_color
{
    RED = 0,
    GREEN = 1,
    BLUE = 2,
};

enum struct pix_format
{
    GREY1,
    GREY2,
    GREY4,
    RGB565_LUT4,
    RGB565_LUT8,
    RGB565,
    RGB888_LUT4,
    RGB888,
};

[[nodiscard]] constexpr size_t to_bitdepth(pix_format fmt) noexcept
{
    switch (fmt)
    {
    case pix_format::GREY1:
    case pix_format::GREY2:
    case pix_format::GREY4:
    case pix_format::RGB888:
        return 24;
    case pix_format::RGB565_LUT4:
    case pix_format::RGB888_LUT4:
        return 4;
    case pix_format::RGB565_LUT8:
        return 8;
    case pix_format::RGB565:
        return 16;
    }
    return 24;
}

[[nodiscard]] constexpr size_t to_pitch(pix_format fmt, size_t width) noexcept
{
    const auto bits{to_bitdepth(fmt)};

    if (bits < 8)
    {
        return width / (8 / bits);
    }

    return width * (bits / 8);
}

[[nodiscard]] constexpr SDL_PixelFormatEnum to_format(pix_format fmt) noexcept
{
    switch (fmt)
    {
    case pix_format::GREY1:
    case pix_format::GREY2:
    case pix_format::GREY4:
    case pix_format::RGB888:
        return SDL_PIXELFORMAT_RGB888;
    case pix_format::RGB565_LUT4:
    case pix_format::RGB888_LUT4:
        return SDL_PIXELFORMAT_INDEX4LSB;
    case pix_format::RGB565_LUT8:
        return SDL_PIXELFORMAT_INDEX8;
    case pix_format::RGB565:
        return SDL_PIXELFORMAT_RGB565;
    }
    return SDL_PIXELFORMAT_RGB888;
}

[[nodiscard]] constexpr size_t get_mask(pix_format fmt, primary_color prime) noexcept
{
    /* 888 */
    constexpr std::array<uint32_t, 3> fmt_888{
        0x0000FF, /* red */
        0x00FF00, /* green */
        0xFF0000, /* blue */
    };
    /* 565 */
    constexpr std::array<uint32_t, 3> fmt_565{
        0x00001F, /* red */
        0x0007E0, /* green */
        0x00F800, /* blue */
    };
    /* mono 1 */
    // constexpr std::array<uint32_t, 3> fmt_mono1{
    //     0x000001, /* red */
    //     0x000001, /* green */
    //     0x000001, /* blue */
    // };
    // /* mono 2 */
    // constexpr std::array<uint32_t, 3> fmt_mono2{
    //     0x000003, /* red */
    //     0x000003, /* green */
    //     0x000003, /* blue */
    // };
    // /* mono 4 */
    // constexpr std::array<uint32_t, 3> fmt_mono4{
    //     0x00000F, /* red */
    //     0x00000F, /* green */
    //     0x00000F, /* blue */
    // };

    const auto &fmt_lut{[=]() {
        switch (fmt)
        {
        case pix_format::RGB565:
        case pix_format::RGB565_LUT4:
        case pix_format::RGB565_LUT8:
            return fmt_565;
        case pix_format::RGB888:
        case pix_format::RGB888_LUT4:
        case pix_format::GREY1:
        case pix_format::GREY2:
        case pix_format::GREY4:
            return fmt_888;
        }
        return fmt_888;
    }()};

    return fmt_lut[static_cast<size_t>(prime)];
}

[[nodiscard]] constexpr size_t compute_buffer_size(size_t width, size_t height, pix_format fmt)
{
    return to_pitch(fmt, width) * height;
}

template <class T = uint8_t> struct frame_buffer
{
    std::span<T> buffer;
    size_t width;
    size_t height;
    pix_format format;
};

} // namespace desktop::screen
#endif
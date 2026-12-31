#include "platform/platform.hpp"

#include <array>
#include <cstdint>
#include <cstdio>
#include <format>
#include <memory>
#include <ratio>
#include <span>
#include <stdexcept>
#include <thread>

#include "gamepad/gamepad_desktop.hpp"
#include "screen/screen_impl.hpp"
#include "screen/screensize.hpp"
#include "screen/sdl_defs.hpp"

#include "rng_impl.hpp"
#include "sdl/sdl_engine.hpp"

#include <fmt/format.h>

namespace bsio::platform
{
namespace
{
std::unique_ptr<desktop::sdl_engine> g_engine;
/* default configuration for the engine.  Other interfaces will fill this in later */
inline constexpr auto WIDTH{screen_impl::PHYSICAL_WIDTH_PIXELS};
inline constexpr auto HEIGHT{screen_impl::PHYSICAL_HEIGHT_PIXELS};
inline constexpr auto FORMAT{desktop::screen::pix_format::RGB888};

std::array<uint8_t, desktop::screen::compute_buffer_size(WIDTH, HEIGHT, FORMAT)> default_data;
desktop::screen::frame_buffer<uint8_t> default_buffer{
    .buffer = std::span(default_data),
    .width = WIDTH,
    .height = HEIGHT,
    .format = FORMAT,
};
// std::future<int> g_result;
} // namespace

bool init() noexcept
try
{
    std::thread([&]() {
        /* initialize the global SDL object, which serves as the global service platform on x86 */
        g_engine = std::make_unique<desktop::sdl_engine>(default_buffer, desktop::gamepad::five::gamepad_input_handler);

        screen_impl::register_sdl_screen(g_engine->get_ref_to_screen());

        const int result{g_engine->run()};
        /* register it's sdl_screen_impl with the external facing API */
        throw std::runtime_error(std::format("result is {}\n", result));
    }).detach();

    std::this_thread::sleep_for(std::chrono::milliseconds{100});
    return true;
}
catch (std::exception &exc)
{
    fmt::print("Error: {}\n", exc.what());
    return false;
}

void sleep_for_ms(uint32_t milliseconds) noexcept
{
    std::this_thread::sleep_for(std::chrono::milliseconds{milliseconds});
}

[[noreturn]] void panic()
{
    throw std::runtime_error("PANIC!");
}

void set_seed(int seed) noexcept
{
    bsio::platform::details::set_seed(seed);
}

[[nodiscard]] uint32_t prng() noexcept
{
    return bsio::platform::details::prng();
}

/** @brief putchar to a file */
int putchar(int c, FILE *file)
{
    return std::putc(c, file);
}

/** @brief flush the char buffer to the file */
int flush(FILE *file)
{
    return std::fflush(file);
}

/** @brief block until next char is received */
int getchar(FILE *file)
{
    return std::getc(file);
}

void spin_until_condition(condition_callback_t condition_cb)
{
    for (;;)
    {
        if (condition_cb())
        {
            break;
        }
    }
}

} // namespace bsio::platform

#include "platform/platform.hpp"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>

#include "keyboard/TinyUsbKeyboard.hpp"
#include "rng_impl.hpp"
#include "screen/TileBuffer.hpp"
#include "screen/screen.hpp"
#include "status_utilities.hpp"
#include "utils/TextConsole.hpp"

#include "pico/stdio.h"
#include "pico/stdio/driver.h"
#include "pico/time.h"
#include "pico/platform.h"
#if defined(BUILD_WITH_STDIO_USB)
#include "pico/stdio_usb.h"
#endif

namespace
{

#if !defined(BUILD_WITH_STDIO_USB)
screen::TextConsole wrt;

/* callbacks for stdio_driver_t */
void my_out_chars(const char *buf, int len)
{
    if (screen::get_format() != screen::Format::GREY1)
    {
        return;
    }
    for (int ii = 0; ii < len; ++ii)
    {
        wrt.putc(buf[ii]);
    }
}
void my_out_flush()
{ /* do nothing, we don't buffer... right meow */
}
int my_in_chars(char *buf, int len)
{
    /* we block until we get all the keys! */
    keyboard::result_t err;
    for (int ii = 0; ii < len; ++ii)
    {
        const char c{keyboard::wait_key(std::chrono::microseconds{100}, err)};
        if (err != keyboard::result_t::SUCCESS)
        {
            return ii;
        }
        buf[ii] = c;
    }
    return len;
}

void stdio_init_mine()
{
    static stdio_driver_t my_driver = {
        .out_chars = my_out_chars,
        .out_flush = my_out_flush,
        .in_chars = my_in_chars,
    };
    stdio_set_driver_enabled(&my_driver, true);
}
#endif

} // namespace

namespace bsio::platform
{
bool init() noexcept
{
    /* TODO platform-specific initialization needs to occur here */
    if (!screen::set_console_mode())
    {
        return false;
    }
#if defined(BUILD_WITH_STDIO_USB)
    stdio_usb_init();
#else
    keyboard::mevenboy::init();
    stdio_init_mine();
#endif
    return true;
}

void sleep_for_ms(uint32_t value) noexcept
{
    sleep_ms(value);
}

[[noreturn]] void panic()
{
    BlinkStatus{BlinkStatus::Milliseconds{250}}.blink_forever();
}

void set_seed(int seed_value) noexcept
{
    details::set_seed(seed_value);
}

uint32_t prng() noexcept
{
    return details::prng();
}

int putchar(int c, FILE *)
{
    return stdio_putchar(c);
}

int flush(FILE *)
{
    stdio_flush();
    return 0;
}

int getchar(FILE *)
{
    return stdio_getchar();
}


void spin_until_condition(condition_callback_t condition_cb)
{
    while(!condition_cb())
    {
        tight_loop_contents();
    }
}

} // namespace bsio::platform

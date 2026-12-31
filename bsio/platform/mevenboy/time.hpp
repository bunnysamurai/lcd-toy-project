#ifndef PLATFORM_MEVENBOY_TIME_HPP
#define PLATFORM_MEVENBOY_TIME_HPP

#include "pico_sdk_clock_details.hpp"

namespace bsio::platform
{
using steady_clock = clock_details::pico_sdk_steady_clock;

[[nodiscard]] constexpr uint32_t to_integral_milliseconds(steady_clock::time_diff_t interval) noexcept
{
    return static_cast<uint32_t>(interval / 1000);
}

[[nodiscard]] constexpr uint32_t to_integral_microseconds(steady_clock::time_diff_t interval) noexcept
{
    return static_cast<uint32_t>(interval);
}

} // namespace bsio::platform

#endif
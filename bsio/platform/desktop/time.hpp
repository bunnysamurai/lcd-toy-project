#ifndef PLATFORM_DESKTOP_TIME_HPP
#define PLATFORM_DESKTOP_TIME_HPP

#include <chrono>

namespace bsio::platform
{

namespace clock_details
{

/* TODO standard API for my clocks... think about utilizing the C++ library chrono? */

/**
    Interface that fulfills embp::clock_details requirements... (should make it a concept, no?)
 */
struct stl_steady_clock
{
    using time_base_t = std::chrono::time_point<std::chrono::steady_clock>;
    using time_diff_t = int64_t; /* to keep things sane with how pico does time, we'll duplicate the interface...
                                    so, this is always in microseconds

                                    TODO I think the correct thing to do is to wrap the pico sdk time code such
                                    that std::chrono just works... but for whatever reason I don't want
                                    std::chrono in the mevenboy code??
                                  */

    [[nodiscard]] static time_base_t now() noexcept
    {
        return std::chrono::steady_clock::now();
    }
    [[nodiscard]] static time_diff_t time_diff(time_base_t from, time_base_t to) noexcept
    {
        return static_cast<time_diff_t>(std::chrono::duration_cast<std::chrono::microseconds>(to - from).count());
    }
    [[nodiscard]] static time_base_t increment_time_point(time_base_t point, time_diff_t dur) noexcept
    {
        return point + std::chrono::microseconds{dur};
    }
    [[nodiscard]] static time_base_t to_time_base(time_diff_t dur) noexcept
    {
        return time_base_t{std::chrono::microseconds{dur}};
    }
};

} // namespace clock_details

using steady_clock = clock_details::stl_steady_clock;

/* TODO this function is a bit of a hack, as a workaround for keeping the interface to platform::sleep_for_ms the same
 * (only accepts a uint32_t)
 * To really fix, the interface to sleep_for_ms should change to accept a time_diff_t
 */
[[nodiscard]] constexpr uint32_t to_integral_milliseconds(steady_clock::time_diff_t interval) noexcept
{
    return static_cast<uint32_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::microseconds(interval)).count());
}
[[nodiscard]] constexpr uint32_t to_integral_microseconds(steady_clock::time_diff_t interval) noexcept
{
    return static_cast<uint32_t>(interval);
}

} // namespace bsio::platform

#endif
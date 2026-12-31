#ifndef RNG_IMPL_HPP
#define RNG_IMPL_HPP

#include <cstdint>

namespace bsio::platform::details
{
void set_seed(int input) noexcept;
[[nodiscard]] uint32_t prng() noexcept;
} // namespace bsio::platform

#endif
#include "rng_impl.hpp"

namespace bsio::platform::details
{
void set_seed(int) noexcept
{
}
[[nodiscard]] uint32_t prng() noexcept
{
    return 42;
}
} // namespace bsio::platform::details
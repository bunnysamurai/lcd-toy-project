#include "rng.hpp"

#include "platform/platform.hpp"

namespace rng
{

void set_seed(int input) noexcept
{
    bsio::platform::set_seed(input);
}

uint32_t prng() noexcept
{
    return bsio::platform::prng();
}
} // namespace rng
#ifndef PLATFORM_HPP
#define PLATFORM_HPP

#include <cstdint>
#include <cstdio>

namespace bsio::platform
{
/** @brief Initialize the platform-specific stuff.
    Please do this before calling any other bsio-related functionality.
 */
[[nodiscard]] bool init() noexcept;

/*===========================================================================
    TODO these next few functions are just kinda thrown in here willy-nilly.
*/

/** @brief Sleeps the current current thread.
 */
void sleep_for_ms(uint32_t milliseconds) noexcept;

/** @brief Panics the system, like when there's an unrecoverable error.
 */
[[noreturn]] void panic();

/** @brief Sets the start seed for the global psudeo-random number generator
 */
void set_seed(int) noexcept;

/** @brief Returns a pseudo-random number.
    If set_seed was not called prior to this, will intialize the generator with a random number that may or may not be
   truely randomly generated.
 */
[[nodiscard]] uint32_t prng() noexcept;


/** @brief putchar to a file */
int putchar(int c, FILE *);

/** @brief flush the char buffer to the file */
int flush(FILE *);

/** @brief block until next char is received */
int getchar(FILE *);

using condition_callback_t = bool(*)();
void spin_until_condition(condition_callback_t);
} // namespace bsio::platform

#endif
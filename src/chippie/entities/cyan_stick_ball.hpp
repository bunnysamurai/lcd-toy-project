#if !defined(CYAN_STICK_BALL_HPP)
#define CYAN_STICK_BALL_HPP

#include "basic_entity.hpp"
#include "chippie/chippie_common.hpp"
#include "chippie/events/event.hpp"
#include "chippie/state/static_map.hpp"

namespace chippie::cyan_stick_ball
{

[[nodiscard]] entity create(state &game_state, Grid::Location xy, direction dir, uint8_t uuid,
                            steady_clock_source::time_base_t next_time = {}) noexcept;

[[nodiscard]] entity_state_machine get_state_functions() noexcept;

/**
    @brief Retrieve velocity for moves of a cyan_stick ball.

    @return Period between individual moves, in microseconds.
 */
[[nodiscard]] steady_clock_source::time_diff_t get_velocity() noexcept;

} // namespace chippie::cyan_stick_ball

#endif
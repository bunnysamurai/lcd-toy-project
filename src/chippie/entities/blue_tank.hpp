#if !defined(BLUE_TANK_HPP)
#define BLUE_TANK_HPP

#include "basic_entity.hpp"
#include "chippie/chippie_common.hpp"
#include "chippie/events/event.hpp"
#include "chippie/state/state.hpp"

namespace chippie::blue_tank
{

[[nodiscard]] entity create(state &game_state, Grid::Location xy, direction dir, uint8_t uuid,
                            steady_clock_source::time_base_t next_time = {}) noexcept;

[[nodiscard]] entity_state_machine get_state_functions() noexcept;

/**
    @brief Retrieve velocity for moves of a purple ball.

    @return Period between individual moves, in microseconds.
 */
[[nodiscard]] steady_clock_source::time_diff_t get_velocity() noexcept;

} // namespace chippie::blue_tank

#endif
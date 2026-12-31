#include "moveable_block.hpp"
#include "chippie/chippie_common.hpp"
#include "chippie/entities/basic_entity.hpp"
#include "chippie/entities/entity_types.hpp"
#include "chippie/events/event.hpp"
#include "chippie/state/terrain_effects.hpp"

#define DEBUG_PRINT
#ifdef DEBUG_PRINT
#include "platform/printf.hpp"
#endif

namespace chippie::moveable_block_entity
{

/*
 ____       _            _
|  _ \ _ __(_)_   ____ _| |_ ___
| |_) | '__| \ \ / / _` | __/ _ \
|  __/| |  | |\ V / (_| | ||  __/
|_|   |_|  |_| \_/ \__,_|\__\___|

*/
namespace
{

constexpr steady_clock_source::time_diff_t MOVEABLE_BLOCK_VELOCITY_US{1'000}; /* time is in us */

[[nodiscard]] std::pair<Grid::Location, direction> move_if_chippie_is_on_us(const entity &ent) noexcept
{
    /*  moveable block is a bit of a special snowflake, in that if chippie is on our location,
        then it is ALWAYS okay to move.  This is because by design part of the logic to move this block is contained in
        chippie_entity.cpp, a la, chippie will check if the space behind the block is clear to move.

        It's also required that moveable blocks are processed before any other entities in the entity list.
        Although for the life of me I can't remember why... it might have been fixed when we updated
        the chippie_entity code to check for clear terrain AND no other entities present in the
        candidate location for the moveable block.
    */

    /* TODO by convention, chippie is always the first entity in the entity_list.. should probably write a test for
     * that. */

    const auto &chippie_as_entity{ent.game_state->entity_list.front()};

    if (ent.loc == chippie_as_entity.loc)
    {
        return std::make_pair(move(ent.loc, chippie_as_entity.facing), chippie_as_entity.facing);
    }

    return std::make_pair(ent.loc, ent.facing);
}

[[nodiscard]] collision_action handle_collision([[maybe_unused]] entity &ent, [[maybe_unused]] entity *collided_entity,
                                                [[maybe_unused]] terrain_type collided_terrain) noexcept
{
    if (collided_entity != nullptr)
    {
        printf("moveable block: collision detected!\n");
        if (collided_entity->identity == entity_type::CHIPPIE)
        {
            register_event(event::event_type::SMUSHED);
        }
        else
        {
            if (ent.game_state->entity_list.front().loc == ent.loc)
            {
                register_event(event::event_type::SMUSHED);
            }
            else
            {
                /* somehow we are overlaid with a non-chippie entity, likely from a cloner. Mark it dead. */
                collided_entity->alive = false;
            }

            return collision_action::NO_ACTION_NEEDED;
        }
    }

    if (check_terrain_is_opaque_for_moveable(ent.facing, collided_terrain))
    {
        return collision_action::NO_ACTION_NEEDED;
    }

    return collision_action::APPLY_NEXT_LOCATION;
}

} // namespace

/*
 ____        _     _ _
|  _ \ _   _| |__ | (_) ___
| |_) | | | | '_ \| | |/ __|
|  __/| |_| | |_) | | | (__
|_|    \__,_|_.__/|_|_|\___|

*/
entity create(state &game_state, Grid::Location xy, direction dir, uint8_t uuid,
              steady_clock_source::time_base_t next_time) noexcept
{
    return {
        .loc = xy,
        .identity = entity_type::MOVEABLE_BLOCK,
        .facing = dir,
        .next_time = next_time,
        .alive = true,
        .trapped = false,
        .uuid = uuid,
        .game_state = &game_state,
    };
}

entity_state_machine get_state_functions() noexcept
{
    return {
        .entry_handler = nullptr,
        .process_move_handler = move_if_chippie_is_on_us,
        .entity_collision_handler = handle_collision,
        .exit_handler = nullptr,
    };
}

[[nodiscard]] steady_clock_source::time_diff_t get_velocity() noexcept
{
    return MOVEABLE_BLOCK_VELOCITY_US;
}

} // namespace chippie::moveable_block_entity
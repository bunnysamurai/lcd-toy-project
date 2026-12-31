#include "gamepad/gamepad.hpp"

#include <iostream>

#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>

#include <cstring>
#include <mutex>

namespace desktop::gamepad::five
{

namespace
{
/* the static state of the gamepad
   we are straight-up emulating what the RP2040 on the mevenboy does

   As someone calls the input handler, we modifiy the global state
   Then, when anyone requests it via get(), we serve up said global
   state
 */
::gamepad::five::State g_state;
std::mutex g_mut_state;
} // namespace

void gamepad_input_handler(const SDL_Event &event)
{
    /*
        we only care about key presses, down or up.
        when a key is pressed, we only care about UP/W,
        DOWN/S, LEFT/A, RIGHT/D, and ENTER/ESC
    */
    if ((event.type != SDL_KEYDOWN) && (event.type != SDL_KEYUP))
    {
        return;
    }

    enum struct Dir
    {
        UP,
        LEFT,
        DOWN,
        RIGHT,
        ETC,
    };
    auto &&modify{[&](::gamepad::five::State &state_var, Dir direction, const auto event_type) {
        std::lock_guard<std::mutex> lck{g_mut_state};
        switch (direction)
        {
        case Dir::UP:
            state_var.up = event_type == SDL_KEYDOWN ? 1 : 0;
            break;
        case Dir::LEFT:
            state_var.left = event_type == SDL_KEYDOWN ? 1 : 0;
            break;
        case Dir::DOWN:
            state_var.down = event_type == SDL_KEYDOWN ? 1 : 0;
            break;
        case Dir::RIGHT:
            state_var.right = event_type == SDL_KEYDOWN ? 1 : 0;
            break;
        case Dir::ETC:
            state_var.etc = event_type == SDL_KEYDOWN ? 1 : 0;
            break;
        }
    }};

    switch (event.key.keysym.sym)
    {
    case SDLK_w:
    case SDLK_UP:
        modify(g_state, Dir::UP, event.type);
        break;
    case SDLK_a:
    case SDLK_LEFT:
        modify(g_state, Dir::LEFT, event.type);
        break;
    case SDLK_s:
    case SDLK_DOWN:
        modify(g_state, Dir::DOWN, event.type);
        break;
    case SDLK_d:
    case SDLK_RIGHT:
        modify(g_state, Dir::RIGHT, event.type);
        break;
    case SDLK_ESCAPE:
    case SDLK_KP_ENTER:
        modify(g_state, Dir::ETC, event.type);
        break;

    default:
        /* nothing to do */
        break;
    }
}

} // namespace desktop::gamepad::five

namespace gamepad::five
{
/* Gamepad Interface */

using desktop::gamepad::five::g_mut_state;
using desktop::gamepad::five::g_state;

void init() noexcept
{
    std::lock_guard<std::mutex> lck{g_mut_state};
    std::memset(&g_state, 0, sizeof(g_state));
}
void deinit() noexcept
{
    std::lock_guard<std::mutex> lck{g_mut_state};
    std::memset(&g_state, 0, sizeof(g_state));
}

[[nodiscard]] ::gamepad::five::State get() noexcept
{
    std::lock_guard<std::mutex> lck{g_mut_state};
    return g_state;
}
} // namespace gamepad::five

namespace gamepad::eight
{

}

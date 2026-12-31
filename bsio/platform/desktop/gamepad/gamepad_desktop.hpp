#ifndef GAMEPAD_DESKTOP_HPP
#define GAMEPAD_DESKTOP_HPP

#include <SDL2/SDL_events.h>

namespace desktop::gamepad::five
{

using gamepad_handler_fn = void (*)(const SDL_Event &);

void gamepad_input_handler(const SDL_Event &);

} // namespace gamepad::five

#endif
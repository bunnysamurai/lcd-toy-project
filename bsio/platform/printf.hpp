#ifndef PLATFORM_PRINTF_HPP
#define PLATFORM_PRINTF_HPP

#ifdef PLATFORM_MEVENBOY
#include "pico/printf.h"
#elif defined(PLATFORM_DESKTOP)
#include <cstdio>
#else
#error "printf.hpp missing for this Platform!"
#endif

#endif
#ifndef PLATFORM_TIME_HPP
#define PLATFORM_TIME_HPP

#ifdef PLATFORM_MEVENBOY
#include "mevenboy/time.hpp"
#elif defined(PLATFORM_DESKTOP)
#include "desktop/time.hpp"
#else
#error "time.hpp missing for this Platform!"
#endif

#endif
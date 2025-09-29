/*
 *  Copyright (C) 2002-2021  The DOSBox Team
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
 */

#ifndef DOSBOX_TIMER_H
#define DOSBOX_TIMER_H

/* underlying clock rate in HZ */
#include <SDL.h>
#include <cassert>
#include <chrono>
#include <thread>

#define PIT_TICK_RATE_IBM 1193182

#define PIT_TICK_RATE_PC98_8MHZ 1996800

#define PIT_TICK_RATE_PC98_10MHZ 2457600

extern unsigned long PIT_TICK_RATE;

//#define GetTicks() SDL_GetTicks()
#define GetTicks() ((Uint32)(MyGetTicks64() & 0xFFFFFFFF))

typedef void (*TIMER_TickHandler)(void);

/* Register a function that gets called every time if 1 or more ticks pass */
void TIMER_AddTickHandler(TIMER_TickHandler handler);
void TIMER_DelTickHandler(TIMER_TickHandler handler);

/* This will add 1 millisecond to all timers */
void TIMER_AddTick(void);

/* Functions for the system control port 61h */
bool TIMER_GetOutput2();
void TIMER_SetGate2(bool in);




extern const std::chrono::steady_clock::time_point system_start_time;

static inline int64_t MyGetTicks64()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - system_start_time)
        .count();
}

static inline int64_t GetTicksUs()
{
    return std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - system_start_time)
        .count();
}

static inline int64_t GetTicksDiff(const int64_t new_ticks, const int64_t old_ticks)
{
    assert(new_ticks >= old_ticks);
    return new_ticks - old_ticks;
}

static inline int64_t GetTicksSince(const int64_t old_ticks)
{
    const auto now = GetTicks();
    return GetTicksDiff(now, old_ticks);
}

static inline int64_t GetTicksUsSince(const int64_t old_ticks)
{
    const auto now = GetTicksUs();
    return GetTicksDiff(now, old_ticks);
}

static inline void Delay(const int64_t milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

static inline void DelayUs(const int64_t microseconds)
{
    std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
}


#endif

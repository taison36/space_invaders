//
// Created by Tykhon Korol on 06.07.25.
//

#ifndef DEFS_H
#define DEFS_H

#include <stdint.h>
#include "SDL.h"
#include "SDL_image.h"
#include "settings.h"

#ifndef bool
typedef int8_t   bool;
#endif
typedef uint8_t   u8;
typedef uint16_t  u16;
typedef uint16_t c16;
typedef int8_t   i8;
typedef int32_t   i32;
typedef uint32_t  u32;
typedef uint64_t  u64;
typedef float     f32;
typedef double    f64;
typedef uintptr_t uptr;
typedef char      byte;
typedef ptrdiff_t size;
typedef size_t    usize;

#ifndef assert
#define assert(c)  while (!(c)) __builtin_unreachable()
#endif

#define countof(a)    (size)(sizeof(a) / sizeof(*(a)))
#define lengthof(s)   (countof(s) - 1)

#ifndef true
#define true 1;
#endif

#ifndef false
#define false 0;
#endif

#endif //DEFS_H

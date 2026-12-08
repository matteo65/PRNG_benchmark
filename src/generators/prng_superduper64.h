/**
 * prng_superduper64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of 64-bit combined "Super Duper" PRNG
 * by G. Marsaglia. It is a combination of 64-bit LCG and 64-bit xorshift.
 *
 * References:
 *
 * https://groups.google.com/g/comp.sys.sun.admin/c/GWdUThc_JUg/m/_REyWTjwP7EJ
 *
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "superduper64"

/**
 * SuperDuper64 PRNG state
 */
typedef struct {
    uint64_t lcg;
    uint64_t xs;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->lcg = 6906969069U * obj->lcg + 1234567U;
    obj->xs ^= (obj->xs << 13);
    obj->xs ^= (obj->xs >> 17);
    obj->xs ^= (obj->xs << 43);
    return obj->lcg + obj->xs;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->lcg = 0x123456789ABCDEFull;
    obj->xs = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

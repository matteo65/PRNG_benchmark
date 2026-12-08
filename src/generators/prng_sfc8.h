/**
 * prng_sfc8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * SFC8 (Small Fast Chaotic 8-bit) PRNG with period at least 2^{8}.
 * An experimental PRNG designed for searching flaws in SFC16,
 * SFC32 and SFC64.
 *
 * https://gist.github.com/imneme/f1f7821f07cf76504a97f6537c818083
 *
 * the author of PractRand (https://sourceforge.net/projects/pracrand/).
 * Some portions of the source code were taken from PractRand that is
 * released as Public Domain.
 *
 * SFC8 "toy" modification was suggested by M.E. O'Neill.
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

#define PRNG_NAME "sfc8"

typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t counter;
} prng_state_t;

static inline uint8_t get_bits8_raw(prng_state_t *obj)
{
    enum {BARREL_SHIFT = 3, RSHIFT = 2, LSHIFT = 1};
    const uint8_t tmp = (uint8_t) (obj->a + obj->b + obj->counter++);
    obj->a = (uint8_t) (obj->b ^ (obj->b >> RSHIFT));
    obj->b = (uint8_t) (obj->c + (obj->c << LSHIFT));
    obj->c = (uint8_t) (rotl8(obj->c, BARREL_SHIFT) + tmp);
    return tmp;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t out = get_bits8_raw(obj); out <<= 8;
    out |= get_bits8_raw(obj); out <<= 8;
    out |= get_bits8_raw(obj);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    obj->a = 0; // a gets mixed in the slowest
    obj->b = (uint8_t) s;
    obj->c = (uint8_t) (s >> 32);
    obj->counter = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

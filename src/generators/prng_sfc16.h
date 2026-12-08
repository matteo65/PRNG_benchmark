/**
 * prng_sfc16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * SFC16 (Small Fast Chaotic 16-bit) PRNG with period at least 2^{16}.
 * This generator is one of the fastest because it doesn't use
 * multiplications. It slightly remembers LFSR based generators but includes
 * a lot of additions. Addition is non-linear operation in GF(2) that prevents
 * problem with MatrixRank and LinearComp tests. The theory behind SFC16
 * is not clear.
 *
 * WARNING! MINIMAL PERIOD IS 2^{16}! IT IS NOT ENOUGH FOR RELIABLE PRACTICAL
 * USAGE! It also fails PractRand 0.94 only at 256 GiB of data, but only if its
 * output is processed as a sequence of 32-bit words (`stdin32`).
 *
 * the author of PractRand (https://sourceforge.net/projects/pracrand/).
 * Some portions of the source code were taken from PractRand that is
 * released as Public Domain.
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

#define PRNG_NAME "sfc16"

typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t c;
    uint16_t counter;
} prng_state_t;

static inline uint16_t get_bits16_raw(prng_state_t *obj)
{
    enum {BARREL_SHIFT = 6, RSHIFT = 5, LSHIFT = 3};
    const uint16_t tmp = (uint16_t) (obj->a + obj->b + obj->counter++);
    obj->a = (uint16_t) (obj->b ^ (obj->b >> RSHIFT));
    obj->b = (uint16_t) (obj->c + (obj->c << LSHIFT));
    obj->c = (uint16_t) (((obj->c << BARREL_SHIFT) | (obj->c >> (16-BARREL_SHIFT))) + tmp);
    return tmp;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t out = get_bits16_raw(obj); 
    out <<= 16;
    out |= get_bits16_raw(obj);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    obj->a = 0; // a gets mixed in the slowest
    obj->b = (uint16_t) s;
    obj->c = (uint16_t) (s >> 32);
    obj->counter = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

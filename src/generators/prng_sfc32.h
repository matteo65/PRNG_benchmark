/**
 * prng_sfc32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * SFC32 (Small Fast Chaotic 32-bit) PRNG with period at least 2^{32}.
 * This generator is one of the fastest because it doesn't use
 * multiplications. It slightly remembers LFSR based generators but includes
 * a lot of additions. Addition is non-linear operation in GF(2) that prevents
 * problem with MatrixRank and LinearComp tests. The theory behind SFC32
 * is not clear.
 *
 * WARNING! MINIMAL PERIOD IS 2^{32}! IT IS NOT ENOUGH FOR RELIABLE PRACTICAL
 * USAGE! Probability to achieve it is low but exactly unknown (even SFC16
 * with 16-bit counter usually passes 32TiB PractRand; but bad seeds are
 * possible).
 *
 * SFC32 passes `brief`, `default` and `full` batteries.
 * It also passes BigCrush (TestU01) and PractRand.
 *
 * the author of PractRand (https://sourceforge.net/projects/pracrand/).
 * Some portions of the source code were taken from PractRand that is
 * released as Public Domain.
 * 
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

#define PRNG_NAME "sfc32"

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t counter;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    enum {BARREL_SHIFT = 21, RSHIFT = 9, LSHIFT = 3};
    const uint32_t tmp = obj->a + obj->b + obj->counter++;
    obj->a = obj->b ^ (obj->b >> RSHIFT);
    obj->b = obj->c + (obj->c << LSHIFT);
    obj->c = ((obj->c << BARREL_SHIFT) | (obj->c >> (32-BARREL_SHIFT))) + tmp;
    return tmp;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    obj->a = 0; // a gets mixed in the slowest
    obj->b = (uint32_t) s;
    obj->c = (uint32_t) (s >> 32);
    obj->counter = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

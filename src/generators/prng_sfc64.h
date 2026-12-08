/**
 * prng_sfc64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * SFC64 (Small Fast Chaotic 64-bit) PRNG with period at least 2^{64}.
 * This generator is one of the fastest because it doesn't use
 * multiplications. It slightly remembers LFSR based generators but includes
 * a lot of additions. Addition is non-linear operation in GF(2) that prevents
 * problem with MatrixRank and LinearComp tests. The theory behind SFC64
 * is not clear.
 *
 * SFC64 passes `brief`, `default` and `full` batteries.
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

#define PRNG_NAME "sfc64"

/**
 * sfc64 state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t counter;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    enum {BARREL_SHIFT = 24, RSHIFT = 11, LSHIFT = 3};
    
    const uint64_t tmp = obj->a + obj->b + obj->counter++;
    obj->a = obj->b ^ (obj->b >> RSHIFT);
    obj->b = obj->c + (obj->c << LSHIFT);
    obj->c = ((obj->c << BARREL_SHIFT) | (obj->c >> (64-BARREL_SHIFT))) + tmp;
    return tmp;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = obj->b = obj->c = 0x123456789ABCDEFull;
    obj->counter = 1;
    for (int i = 0; i < 16; i++) {
        prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

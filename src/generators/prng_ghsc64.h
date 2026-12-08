/**
 * prng_ghsc64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * GhostScramble64 - a nonlinear (chaotic) PRNG that has a linear
 * part and its period is at least \f$ 2^64 \f$. Also known as QuarkBurst64.
 * See ghsc256.c for details.
 * 
 * References:
 *
 * 1. https://github.com/wprsns/ghostscramble/blob/master/ghostscramble.c
 * 2. https://github.com/eightomic/quarkburst
 * 3. https://www.reddit.com/r/RNG/comments/1ul2fc7/ghostscramble_the_fastest_prng_in_the_universe/
 * 4. https://eightomic.com/
 * 5. https://awesome.ecosyste.ms/projects/github.com%2Fwilliamstaffordparsons%2Fghostscramble
 *
 * William Stafford Parsons.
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

#define PRNG_NAME "ghsc64"

/**
 * GhostScramble64/QuarkBurst64 PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->a = rotl64(obj->a, 29) ^ obj->b;
    obj->b += 1111111111111111;
    obj->c = rotl64(obj->c, 41) + obj->a;
    return obj->c;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

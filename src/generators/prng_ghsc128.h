/**
 * prng_ghsc128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * GhostScramble128 - a nonlinear (chaotic) PRNG that has a linear
 * part and its period is at least \f$ 2^64 \f$. Also known as QuarkBurst128.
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

#define PRNG_NAME "ghsc128"

/**
 * GhostScramble128/QuarkBurst128 PRNG state.
 */
typedef struct {
    uint64_t output[2];
    uint64_t a;
    uint64_t b;
    uint64_t c;
    int pos;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == 2) {
        obj->a = rotl64(obj->a, 29) ^ obj->b;
        obj->b += 11111111111111111;
        obj->output[0] = obj->a + obj->c;
        obj->c = rotl64(obj->c, 43) + obj->a;
        obj->output[1] = (obj->a + obj->b) ^ obj->c;
        obj->pos = 0;
    }
    return obj->output[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
    obj->pos = 2;    
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

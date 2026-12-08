/**
 * prng_mwc8222.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A multiply-with-carry generator MWC8222 by G.Marsaglia also known
 * as MWC256.
 * It is a typical MWC generator with a large 256 lag designed for
 * 32-bit computers like 80386. It seems that there were several versions with
 * several different multipliers, we use one from [1-3].
 *
 * References:
 *
 * 1. https://www.doornik.com/research.html
 * 2. http://school.anhb.uwa.edu.au/personalpages/kwessen/shared/Marsaglia03.html
 * 3. https://groups.google.com/g/comp.lang.c/c/qZFQgKRCQGg
 * 4. https://groups.google.com/g/sci.math/c/k3kVM8KwR-s/m/jxPdZl8XWZkJ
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

#define PRNG_NAME "mwc8222"

/**
 * MWC8222 PRNG state.
 */
typedef struct {
    uint32_t x[256]; ///< Generated values
    uint32_t c; ///< Carry
    uint8_t pos; ///< Current position in the buffer
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->pos = 255;
    obj->c = 362436; // Must be less than 809430660
    for (size_t i = 0; i < 256; i++) {
    seed += i;
        obj->x[i] = (uint32_t) (pcg_bits64(&seed) >> 32);
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 809430660ULL;
    const uint64_t t = a * obj->x[++obj->pos] + obj->c;
    obj->c = (uint32_t) (t >> 32);
    obj->x[obj->pos] = (uint32_t) t;
    return obj->x[obj->pos];
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

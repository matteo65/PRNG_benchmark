/**
 * prng_lfib4.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of LFIB4 generator by G.Marsaglia.
 * Fails some statistical tests due to low quality of lower bits. 
 * References:
 *
 * 1. http://www.cse.yorku.ca/~oz/marsaglia-rng.html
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

#define PRNG_NAME "lfib4"

typedef struct {
    uint32_t t[256];
    uint8_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t *t = obj->t;
    obj->c++;
    const uint8_t c1 = (uint8_t) (obj->c + 58U);
    const uint8_t c2 = (uint8_t) (obj->c + 119U);
    const uint8_t c3 = (uint8_t) (obj->c + 178U);
    t[obj->c] += t[c1] + t[c2] + t[c3];
    return t[obj->c];
}

/**
 * @param jcong0 Marsaglia's default is 12345
 */
static void prng_state_t_init(prng_state_t *obj, uint32_t jcong0)
{
    uint32_t z = 12345, w = 65435, xs = 34221, jcong = jcong0;
    // Use Marsaglia's original procedure for LFIB4 initailization
    //uint64_t state = 0x123456789ABCDEFull;
    for (int i = 0; i < 256; i++) {
        // KISS99 iteration
        z = 36969U * (z & 65535) + (z >> 16);
        w = 18000U * (w & 65535) + (w >> 16);
        jcong = 69069U * jcong + 1234567U;
        xs ^= (xs << 17); // Note: bad SHR3 from original is kept here!
        xs ^= (xs >> 13);
        xs ^= (xs << 5);
        const uint32_t mwc = (z << 16) + w;
        const uint32_t kiss = (mwc ^ jcong) + xs;
        // Write to LFIB4 table
        obj->t[i] = kiss;
    }
    obj->c = 0;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 12345);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

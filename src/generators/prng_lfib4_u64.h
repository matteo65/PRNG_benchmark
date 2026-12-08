/**
 * prng_lfib4_u64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification LFIB4 generator by G.Marsaglia that uses 64-bit values
 * and returns only upper 32 bits of these values. Has much higher quality than
 * the original 32-bit generator.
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

#define PRNG_NAME "lfib4_u64"

typedef struct {
    uint64_t t[256];
    uint8_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t *t = obj->t;
    obj->c++;
    const uint8_t c1 = (uint8_t) (obj->c + 58U);
    const uint8_t c2 = (uint8_t) (obj->c + 119U);
    const uint8_t c3 = (uint8_t) (obj->c + 178U);
    t[obj->c] += t[c1] + t[c2] + t[c3];
    return t[obj->c] >> 32;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t i = 0; i < 256; i++) {
    state += i;
        obj->t[i] = pcg_bits64(&state);
    }
    obj->c = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

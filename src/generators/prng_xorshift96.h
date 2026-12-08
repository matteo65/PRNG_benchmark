/**
 * prng_xorshift96.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of 96-bit LSFR generator proposed by G. Marsaglia.
 * 
 *
 * References:
 * 
 * - Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *   V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 *
 * Notes about shifts triples:
 *
 * - [13, 19, 3] - good bspace in brief, 4/5 tests failed
 * - [10, 5, 26], [1, 17, 2] and [10, 1, 26] fail bspace and/or gap tests.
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

#define PRNG_NAME "xorshift96"

/**
 * Xorshift96 PRNG state
 */
typedef struct {
    uint32_t x;
    uint32_t y; 
    uint32_t z;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t t = obj->x ^ (obj->x << 13); // a
    t ^= t >> 19; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = (obj->z ^ (obj->z >> 3)) ^ t; // c
    return obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->z = 0xABCDEF98;
    if (obj->z == 0) { // State mustn't be all zeros
        obj->z = 0xDEADBEEF;
    }        
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

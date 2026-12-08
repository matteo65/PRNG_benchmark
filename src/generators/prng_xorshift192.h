/**
 * prng_xorshift192.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorshift192 is a 64-bit modification of the classical xorshift
 * generator suggested by G. Marsaglia.
 * The shifts triples for xorshift192 were found by Yura Sokolov.
 * especially `hamming_distr` and `bspace` tests.
 *
 * References:
 *
 * 1. https://github.com/funny-falcon/xorshift256and192
 * 2. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *   V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 *
 * Notes about triples:
 *
 * - Probably good triple: [39 23 3]
 * - Probably acceptable triple: [51 1 3], [19 33 5], [49 3 13]
 * - Not so bad triples (less problems with birthday spacings
 *   in brief battery, but bad HW test): [37 9 42], [36 23 32], [16 19 45],
 *   [30 29 8], [31 25 36]
 * - Bad triples (fail birthday spacings and/or gap test):
 *   [11 3 17], [11 1 11], [11 3 14], [13 1 50], [5 19 7], [11 43 2], [13 11 1]
 *
 * the xorshift192 modification was designed by Yura Sokolov. Tuning and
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

#define PRNG_NAME "xorshift192"

/**
 * Xorshift192 PRNG state
 */
typedef struct {
    uint64_t x;
    uint64_t y; 
    uint64_t z;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t t = obj->x ^ (obj->x << 39); // a
    t ^= t >> 23; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = (obj->z ^ (obj->z >> 3)) ^ t; // c
    return obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    if (obj->z == 0) { // State mustn't be all zeros
        obj->z = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

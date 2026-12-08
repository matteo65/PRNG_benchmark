/**
 * prng_xorshift160.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of 160-bit LSFR generator proposed by G. Marsaglia.
 * 
 *
 * References:
 * 
 * - Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *   V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 *
 * Notes about shifts triples from Marsaglia article:
 *
 * - [7,13,6] - fairly good
 * - [2,1,4] and [1,1,20] - bad, bspace/gap tests failures at brief.
 *
 * Some triples found by A.L. Voskov:
 *
 * Acceptable: [19 3 11]
 * - brief(3/4), default(6/7), full(9/10)
 * - passes smallcrush, crush:only mrank/lincomp failures
 *
 * Bad: [1 3 4], [5 1 1], [5 3 27], [5 3 29], [2,3,7],
 * [21,7,3], [7,23,2].
 *
 * Medicore: [13 9 3] (smallcrush/crush failures, maxoft)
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

#define PRNG_NAME "xorshift160"

/**
 * Xorshift96 PRNG state
 */
typedef struct {
    uint32_t x;
    uint32_t y; 
    uint32_t z;
    uint32_t w;
    uint32_t v;
} prng_state_t;

// good: [13 9 3](at brief(3/4), default(6/7), full(9/10), maxoft/smallcrush-????, crush - also bad! )
//       [19 3 11](at brief(3/4), default(6/7), full(9/10) ) : passes smallcrush!, crush:only mrank/lincomp
static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t t = obj->x ^ (obj->x << 19); // a
    t ^= t >> 3; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = obj->v;
    obj->v = (obj->v ^ (obj->v >> 11)) ^ t; // c
    return obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->z = 0xABCDEF98;
    obj->w = 0x98FEDCBA;
    obj->v = 123456789;
    if (obj->v == 0) { // State mustn't be all zeros
        obj->v = 0xDEADBEEF;
    }        
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

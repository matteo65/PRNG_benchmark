/**
 * prng_lcg64bd.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit LCG with Bays-Durham shuffle.
 * 
 *
 * References:
 * 
 * 1. C. Bays, S. D. Durham. Improving a Poor Random Number Generator //
 *    ACM Transactions on Mathematical Software (TOMS). 1976. V. 2. N 1.
 *    P. 59-64. https://doi.org/10.1145/355666.355670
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

#define PRNG_NAME "lcg64bd"

#define TBL_SIZE 32
#define TBL_INDMASK 0x1F

typedef struct {
    uint64_t lcg;
    uint32_t t[TBL_SIZE];
    uint32_t z;
} prng_state_t;

static inline uint32_t lcg64_next(prng_state_t *obj)
{
    obj->lcg = 6906969069U * obj->lcg + 1234567U;
    return (uint32_t) (obj->lcg >> 32);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const int j = obj->z & TBL_INDMASK;
    obj->z = obj->t[j];
    obj->t[j] = lcg64_next(obj);
    return obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{                                             
    obj->lcg = 0x123456789ABCDEFull;
    for (int i = 0; i < TBL_SIZE; i++) {
        obj->t[i] = lcg64_next(obj);
    }
    obj->z = lcg64_next(obj);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

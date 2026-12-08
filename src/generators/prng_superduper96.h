/**
 * prng_superduper96.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of 32-bit combined "Super Duper" PRNG
 * by G. Marsaglia et al.
 * SuperDuper73 is a combined generator based on 32-bit "69069"
 * MCG and xorshift32 LFSR. Proposed in the next work:
 *
 * - Marsaglia G.,, Ananthanarayanan K., Paul N. 1973. How to use the McGill
 *   random number package SUPER-DUPER. Tech. rep., School of Computer
 *   Science, McGill University, Montreal, Canada.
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

#define PRNG_NAME "superduper96"

/**
 * SuperDuper96 PRNG state
 */
typedef struct {
    uint32_t lcg;
    uint32_t xs;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->lcg = 69069u * obj->lcg + 12345u;
    obj->xs ^= obj->xs >> 13;
    obj->xs ^= obj->xs << 17;
    obj->xs ^= obj->xs >> 5;
    return obj->lcg + obj->xs;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->lcg = (uint32_t) (seed & 0xFFFFFFFF);
    obj->xs  = (uint32_t) (seed >> 32);
    if (obj->xs == 0) {
        obj->xs = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

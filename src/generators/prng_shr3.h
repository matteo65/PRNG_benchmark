/**
 * prng_shr3.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of SHR3 - classic 32-bit LSFR generator
 * proposed by G. Marsaglia.
 * Fails almost all statistical tests. Note: some versions of
 * SHR3 contain a typo and use [17,13,5] instead of [13,17,5].
 *
 * References:
 *
 * - https://eprint.iacr.org/2011/007.pdf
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

#define PRNG_NAME "shr3"

/**
 * RANDU PRNG state
 */
typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    obj->x ^= (obj->x << 13);
    obj->x ^= (obj->x >> 17);
    obj->x ^= (obj->x << 5);
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678 | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

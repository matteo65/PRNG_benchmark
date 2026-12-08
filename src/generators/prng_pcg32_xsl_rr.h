/**
 * prng_pcg32_xsl_rr.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG32_XSL_RR generator: PCG modification based on 64-bit LCG
 * that uses XSL-RR output function.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "pcg32_xsl_rr"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = obj->x * 6906969069ull + 1ull;
    const uint32_t xored = (uint32_t) ((obj->x >> 32) ^ (obj->x & 0xFFFFFFFF));
    return rotr32(xored, (int) (obj->x >> 58));
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

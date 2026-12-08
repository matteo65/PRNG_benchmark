/**
 * prng_wich2006.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Wichmann-Hill generator (2006 version).
 * This implementation is based on integer arithmetics and returns
 * 32-bit unsigned integers instead of single-precision floats. It passes
 *
 * References:
 *
 * 1. B.A. Wichmann, I.D. Hill. Generating good pseudo-random numbers //
 *    Computational Statistics & Data Analysis. 2006. V. 51. N 3. P.1614-1622.
 *    https://doi.org/10.1016/j.csda.2006.05.019.
 *
 * 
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

#define PRNG_NAME "wich2006"

typedef struct {
    uint32_t s[4];
} prng_state_t;

static const uint64_t
    WH06_A0 = 11600, WH06_MOD0 = 2147483579,
    WH06_A1 = 47003, WH06_MOD1 = 2147483543,
    WH06_A2 = 23000, WH06_MOD2 = 2147483423,
    WH06_A3 = 33000, WH06_MOD3 = 2147483123;

static uint64_t prng_next(prng_state_t *obj)
{
    // Update generator state
    uint32_t *s = obj->s;
    s[0] = (uint32_t) ((WH06_A0 * s[0]) % WH06_MOD0);
    s[1] = (uint32_t) ((WH06_A1 * s[1]) % WH06_MOD1);
    s[2] = (uint32_t) ((WH06_A2 * s[2]) % WH06_MOD2);
    s[3] = (uint32_t) ((WH06_A3 * s[3]) % WH06_MOD3);
    // Output function
    uint64_t s0 = ((uint64_t) s[0] << 32) / WH06_MOD0;
    uint64_t s1 = ((uint64_t) s[1] << 32) / WH06_MOD1;
    uint64_t s2 = ((uint64_t) s[2] << 32) / WH06_MOD2;
    uint64_t s3 = ((uint64_t) s[3] << 32) / WH06_MOD3;
    return (s0 + s1 + s2 + s3) & 0xFFFFFFFF;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s1 = 0x123456789ABCDEFull;
    uint64_t s2 = 0x987654321FEDCBAull;
    obj->s[0] = (uint32_t) (1 + (s1 % (WH06_MOD0 - 1)));
    obj->s[1] = (uint32_t) (1 + ((s1 >> 32) % (WH06_MOD1 - 1)));
    obj->s[2] = (uint32_t) (1 + (s2 % (WH06_MOD2 - 1)));
    obj->s[3] = (uint32_t) (1 + ((s2 >> 32) % (WH06_MOD3 - 1)));
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

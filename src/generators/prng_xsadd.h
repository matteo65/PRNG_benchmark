/**
 * prng_xsadd.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * XSADD LFSR-based generator with a simple output scrambler.
 *
 * Fails the linear complexity/matrix rank test in the lowest bit(s), also
 * fails `hamming_distr` and `hamming_ot_values` tests from the `default`
 * battery. Speed is around 1.5-2 cpb, i.e. it may be slower than hardware
 * accelerated AES or ChaCha8.
 *
 * References:
 *
 * 1. https://www.math.sci.hiroshima-u.ac.jp/m-mat/MT/XSADD/
 * 2. https://github.com/MersenneTwister-Lab/XSadd
 *
 * Makoto Matsumoto.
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

#define PRNG_NAME "xsadd"

/**
 * XSADD pseudorandom number generator state.
 */
typedef struct {
    uint32_t x[4];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t *x = obj->x;
    uint32_t t = x[0];
    t ^= t << 15;
    t ^= t >> 18;
    t ^= x[3] << 11;
    x[0] = x[1];
    x[1] = x[2];
    x[2] = x[3];
    x[3] = t;
    return x[2] + x[3];
}

static void prng_state_t_warmup(prng_state_t *obj)
{
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    seeds_to_array_u32(obj->x, 4);
    if (obj->x[0] == 0 && obj->x[1] == 0 && obj->x[2] == 0 && obj->x[3] == 0) {
        obj->x[0] = 0x12345678;
        obj->x[1] = 0x87654321;
        obj->x[2] = 0xABCDEF00;
        obj->x[3] = 0xFEBCBA00;
    }
    prng_state_t_warmup(obj);
}

/**
 * An internal self test that uses test vectors from the reference
 * implementation.
 */

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

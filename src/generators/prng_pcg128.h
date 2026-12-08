/**
 * prng_pcg128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * pcg_oneseq_128_xsh_rs_64 (permuted conguential generator)
 * by Melissa O'Neill.
 * Spectral test results for the multiplier:
 *
 *    t = 2; mu = 2.4863; fd = .8278; log2(v) = 63;
 *    t = 3; mu = 1.5771; fd = .6433; log2(v) = 42;
 *    t = 4; mu = 2.2601; fd = .6917; log2(v) = 31;
 *    t = 5; mu = 1.8806; fd = .6611; log2(v) = 25;
 *    t = 6; mu = 3.4923; fd = .7259; log2(v) = 21;
 *    t = 7; mu = 1.8534; fd = .6500; log2(v) = 18;
 *    t = 8; mu = 2.0975; fd = .6511; log2(v) = 15;
 *    Merit = .6433; Merit_H = .7295
 *
 * References:
 *
 * 1. https://github.com/imneme/pcg-c/blob/master/include/pcg_variants.h
 * 2. https://www.pcg-random.org/
 * 3. https://pcg.di.unimi.it/pcg128-speed.c
 *
 * developed by Melissa O'Neill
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

#define PRNG_NAME "pcg128"

typedef struct {
    uint64_t x_low;
    uint64_t x_high;
} prng_state_t;

static inline uint64_t prng_state_t_a128_iter(prng_state_t *obj,
    const uint64_t a_high, const uint64_t a_low, const uint64_t c)
{
    umuladd_128x128p64w(a_high, a_low, &obj->x_high, &obj->x_low, c);
    return obj->x_high;
}

static inline void prng_state_t_seed(prng_state_t *obj)
{
    obj->x_high = 0x123456789;
    obj->x_low = 0xABCDEF | 0x1; // For MCG
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a_hi = 2549297995355413924ULL;
    static const uint64_t a_lo = 4865540595714422341ULL;
    static const uint64_t c_hi = 6364136223846793005ULL;
    static const uint64_t c_lo = 1442695040888963407ULL;
    // LCG state increment
    prng_state_t_a128_iter(obj, a_hi, a_lo, c_lo);
    obj->x_high += c_hi;
    // Output function
    // xs = (x >> 43) ^ x
    const uint64_t xs_hi = obj->x_high ^ (obj->x_high >> 43);
    const uint64_t xs_lo = obj->x_low  ^ (obj->x_high << 21);
    // xs >> (x >> 124) + 45)
    const unsigned int sh = (unsigned int) ((obj->x_high >> 60U) + 45U);
    return (xs_hi << (64U - sh)) | (xs_lo >> sh);
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_seed(obj);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_pcg64_xsl_rr.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG64 PRNG implementation with PCG-XSL-RR output function.
 * PCG (permuted congruental generators) is a family of pseudorandom
 * number generators invented by M.E. O'Neill. This version has 128-bit state
 * and 64-bit output and its period is \f$2^{128}\f$. It passes all batteries
 *
 * This variant of PCG is commonly used in numerical libraries such as NumPy
 * and SciPy. Its only drawback is dependence on 128-bit integer arithmetics
 * that is outside of C99 standard and relies on non-portable extensions.
 *
 * PCG64 with RCG-XSL-RR output function also passes SmallCrush, Crush and
 * BigCrush batteries from TestU01.
 * 
 * (https://pcg-random.org).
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

#define PRNG_NAME "pcg64_xsl_rr"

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

static inline uint64_t prng_next(prng_state_t *obj)
{
    // Just ordinary 128-bit LCG
    (void) prng_state_t_a128_iter(obj, 0x2360ED051FC65DA4, 0x4385DF649FCCF645, 1);    
    // Output XSL RR function
    const uint64_t x_lo = obj->x_low, x_hi = obj->x_high;
    const int rot = (int) (x_hi >> 58); // 64 - 6
    const uint64_t xsl = x_hi ^ x_lo;
    return rotr64(xsl, rot);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x_high = 0x123456789;
    obj->x_low = 0x987654321 | 0x1; // For MCG
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

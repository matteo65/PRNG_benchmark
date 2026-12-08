/**
 * prng_pqrng128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A nonlinear 64-bit generator with an invertible mapping.
 * This PRNG is developed by Karl-Uwe Frank and is based
 * on a nonlinear invertible mapping. 
 * See details in the `prng_pqrng32.h` file.
 *
 * 1. http://www.freecx.co.uk/pqRNG/
 * 2. V. S. Anachin. Uniformly distributed sequences of p-adic integers //
 *    Mathematical Notes. 1994. V. 55. P. 109-133.
 *    https://doi.org/10.1007/BF02113290 
 *
 * pqrng algorithm was developed by Karl-Uwe Frank and is based
 * on invertible mappings suggested by V. S. Anashin.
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

#define PRNG_NAME "pqrng128"

typedef struct {
    uint64_t x_low;
    uint64_t x_high;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t r = 0x517CC1B727220A95; // (mod8 = 5)
    static const uint64_t p = 0x9E3779B97F4A7C13; // (mod8 = 3)
    // obj->x = (obj->x ^ r) * p;
    uint64_t mul0_high;
    obj->x_low ^= r;
    obj->x_high ^= r;
    obj->x_low = unsigned_mul128(p, obj->x_low, &mul0_high);
    obj->x_high = p * obj->x_high + mul0_high;
    return obj->x_high;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x_high = 0x123456789ABCDEFull;
    obj->x_low = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

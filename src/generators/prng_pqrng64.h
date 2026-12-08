/**
 * prng_pqrng64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A nonlinear 32-bit generator with an invertible mapping.
 * This PRNG is developed by Karl-Uwe Frank and is based
 * on a nonlinear invertible mapping. See details in the `pqrng32.c`
 * file.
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

#define PRNG_NAME "pqrng64"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t r = 0x517CC1B727220A95; // (mod8 = 5)
    static const uint64_t p = 0x9E3779B97F4A7C13; // (mod8 = 3)
    obj->x = (obj->x ^ r) * p;
    return obj->x >> 32;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

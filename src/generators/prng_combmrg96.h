/**
 * prng_combmrg96.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * References:
 *
 * 1. Pierre L'Ecuyer. Combined Multiple Recursive Random Number Generators //
 *    Operations Research. 1996. V.44. N 5. P.816-822.
 *    https://doi.org/10.1287/opre.44.5.816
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

#define PRNG_NAME "combmrg96"

typedef struct {
    int32_t x[3]; ///< (x_{n-1}, x_{n-2}, x_{n-3})
    int32_t y[3]; ///< (y_{n-1}, y_{n-2}, y_{n-3})
} prng_state_t;

static const int64_t a2 = 63308, a3 = -183326, m1 = 2147483647,
                     b2 = 86098, b3 = -539608, m2 = 2145483479;

static uint64_t prng_next(prng_state_t *obj)
{
    int32_t *x = obj->x, *y = obj->y;
    // Component 1
    int64_t p1 = (a2*x[1] + a3*x[2]) % m1;
    if (p1 < 0) p1 += m1;
    x[2] = x[1]; x[1] = x[0]; x[0] = (int32_t) p1;
    // Component 2
    int64_t p2 = (b2*y[1] + b3*y[2]) % m2;
    if (p2 < 0) p2 += m1;
    y[2] = y[1]; y[1] = y[0]; y[0] = (int32_t) p2;
    // Output function
    const int32_t out = (int32_t) (
        (y[0] < y[1]) ? (y[0] - y[1] + m1) : (y[0] - y[1])
    );
    return (uint32_t)out << 1;    
}

static inline void prng_seed(prng_state_t *obj)
{
    for (int i = 0; i < 3; i++) {
        obj->x[i] = (int32_t) (0x12345678 % (m1 - 1) + 1);
        obj->y[i] = (int32_t) (0x87654321 % (m2 - 1) + 1);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

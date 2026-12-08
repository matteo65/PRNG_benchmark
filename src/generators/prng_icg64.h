/**
 * prng_icg64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Inversive congruential generator with prime modulus.
 * This generator is very slow, much slower than DES, 3DES,
 * Magma and Kuznyechik. Has a period around 2^63.
 *
 * The algorithm for modular inversion is taken from [2] (see algorithm 2.20).
 * A similar algorithm is used in TestU01 sources.
 *
 * References:
 *
 * 1. Eichenauer-Herrmann J. Inversive Congruential Pseudorandom Numbers:
 *    A Tutorial // International Statistical Review. 1992. V. 60. N 2.
 *    P. 167-176. https://doi.org/10.2307/1403647
 * 2. Hankerson D., Menezes A., Vanstone S. Guide to elliptic curve
 *    cryptography. 2004. Springer-Verlag New York Inc.
 *    https://doi.org/10.1007/b97644
 *
 * Python code for generating reference values:
 *
 *     x = 12345
 *     for i in range(0, 10000):
 *         x = (pow(x, -1, 2**63 - 25) + 1) % (2**63 - 25)
 *     print(hex(x * 2))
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

#define PRNG_NAME "icg64"

static const int64_t ICG64_MOD = 0x7fffffffffffffe7; // 2^63 - 25

typedef struct {
    int64_t x;
} prng_state_t;

/**
 * Calculates \f$ f^{-1} \mod p \f$ using Algorithm 2.20 from
 * Hankenson et al. [2].
 */
int64_t modinv64(int64_t p, int64_t a)
{
    int64_t u = a, v = p, x1 = 1, x2 = 0;
    if (a == 0) return 0;
    while (u != 1) {
        const int64_t q = v / u;
        const int64_t r = v - q * u;
        const int64_t x = x2 - q * x1;
        v = u; u = r; x2 = x1; x1 = x;
    }
    if (x1 < 0)
        x1 += p;
    return x1;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = (modinv64(ICG64_MOD, obj->x) + 1) % ICG64_MOD;
    return (uint64_t) obj->x >> 31;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = (int64_t) (0x123456789ABCDEFull % (uint64_t) ICG64_MOD);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

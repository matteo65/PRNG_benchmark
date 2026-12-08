/**
 * prng_icg31x2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combination of two 31-bit inversive congruential generators with
 * prime modulus.
 * This algorithm is slightly faster than 63-bit ICG with prime modulus
 * but is still much slower than AES-128 or ChaCha12. Has a period
 * around 2^62. Fails the `sumcollector` test from the `full` battery.
 *
 * References:
 *
 * 1. Eichenauer-Herrmann J. Inversive Congruential Pseudorandom Numbers:
 *    A Tutorial // International Statistical Review. 1992. V. 60. N 2.
 *    P. 167-176. https://doi.org/10.2307/1403647
 * 2. Lemire D. Computing the inverse of odd integers
 *    https://lemire.me/blog/2017/09/18/computing-the-inverse-of-odd-integers/
 * 3. Hurchalla J. An Improved Integer Modular Multiplicative Inverse
 *    (modulo 2^w). 2022. https://arxiv.org/pdf/2204.04342
 * 3. https://arxiv.org/pdf/1209.6626v2
 *
 * Python code for generating reference values:
 *
 *      x, y = 12345, 67890
 *      for i in range(0, 10000):
 *          x = (pow(x, -1, 2**31 - 1) + 1) % (2**31 - 1)
 *          y = (pow(y, -1, 2**31 - 19) + 1) % (2**31 - 19)
 *      u = x ^ (y * 2)
 *      print(hex(u))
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

#define PRNG_NAME "icg31x2"

static const int32_t ICG32_MOD1 = 0x7FFFFFFF; ///< \f$ 2^{31} - 1 \f$
static const int32_t ICG32_MOD2 = 0x7FFFFFED; ///< \f$ 2^{31} - 19 \f$

typedef struct {
    int32_t x1;
    int32_t x2;
} prng_state_t;

/**
 * Calculates \f$ f^{-1} \mod p \f$ using Algorithm 2.20 from
 * Hankenson et al. [2].
 */
int32_t modinv32(int32_t p, int32_t a)
{
    int32_t u = a, v = p, x1 = 1, x2 = 0;
    if (a == 0) return 0;
    while (u != 1) {
        const int32_t q = v / u;
        const int32_t r = v - q * u;
        const int32_t x = x2 - q * x1;
        v = u; u = r; x2 = x1; x1 = x;
    }
    if (x1 < 0)
        x1 += p;
    return x1;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x1 = (modinv32(ICG32_MOD1, obj->x1) + 1) % ICG32_MOD1;
    obj->x2 = (modinv32(ICG32_MOD2, obj->x2) + 1) % ICG32_MOD2;
    return (uint32_t) obj->x1 ^ ( (uint32_t) obj->x2 << 1);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x1 = (int32_t) (0x12345678 % (uint32_t) ICG32_MOD1);
    obj->x2 = (int32_t) (0x87654321 % (uint32_t) ICG32_MOD2);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

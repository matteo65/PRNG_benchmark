/**
 * prng_hicg64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Hybrid inversive congruential generator with power of 2 modulus.
 * This algorithm is much faster than 63-bit ICG with prime modulus.
 * But is still slower than hardware AES-128 or SIMD ChaCha12. Has a period
 * around 2^63.
 *
 * If upper 32 bits are analysed - fails the `bspace8_8d`, `bspace4_8d_dec`,
 * `bspace4_16d` tests. If all 64 bits are analysed - fails almost everything.
 * Note: even its HIGHER bits fail the birthday spacings test with decimation
 * with `step = 4096`, i.e. from the `brief` battery.
 *
 * References:
 *
 * 1. Riera C., Roy T., Sarkar S., Pantelimon S. A Hybrid Inversive Congruential
 *    Pseudorandom Number Generator with High Period. // European Journal of Pure
 *    and Applied Mathematics. 2021. V.14 N 1. P. 1-18.
 *    https://doi.org/10.29020/nybg.ejpam.v14i1.3852
 * 2. Eichenauer-Herrmann J. Inversive Congruential Pseudorandom Numbers:
 *    A Tutorial // International Statistical Review. 1992. V. 60. N 2.
 *    P. 167-176. https://doi.org/10.2307/1403647
 * 3. Lemire D. Computing the inverse of odd integers
 *    https://lemire.me/blog/2017/09/18/computing-the-inverse-of-odd-integers/
 * 4. Hurchalla J. An Improved Integer Modular Multiplicative Inverse
 *    (modulo 2^w). 2022. https://arxiv.org/pdf/2204.04342
 * 5. https://arxiv.org/pdf/1209.6626v2
 *
 * Python code for generating reference values:
 *
 *     a, b, c = 1886906, 706715, 807782
 *     x_m1, x_m2 = 1725239, 430227
 *     for i in range(0, 10000):
 *         x_new = (a * pow(x_m1, -1, 2**64) + b * x_m2 + c) % 2**64;
 *         x_m2, x_m1 = x_m1, x_new
 *     print(hex(x_m1))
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

#define PRNG_NAME "hicg64"

typedef struct {
    uint64_t x_m1;
    uint64_t x_m2;
} prng_state_t;

static inline uint64_t f64(uint64_t x, uint64_t y)
{
    return y * (2 - y * x); 
}

static uint64_t modinv64_p2(uint64_t x)
{
    uint64_t y = (3 * x) ^ 2; // 5 bits
    y = f64(x, y); // 10 bits
    y = f64(x, y); // 20 bits
    y = f64(x, y); // 40 bits
    y = f64(x, y); // 80 bits
    return y;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 1886906, b = 706715, c = 807782;
    const uint64_t x_new = a * modinv64_p2(obj->x_m1) + b * obj->x_m2 + c;
    obj->x_m2 = obj->x_m1;
    obj->x_m1 = x_new;
    return x_new;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x_m1 = 0x123456789ABCDEFull | 0x1;
    obj->x_m2 = 0x987654321FEDCBAull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

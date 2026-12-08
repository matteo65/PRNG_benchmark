/**
 * prng_mwc192.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC192 - 192-bit PRNG based on MWC method.
 * Multiply-with-carry PRNG with a period about 2^191.
 * Passes SmallCrush, Crush and BigCrush tests.
 *
 *    import sympy
 *    a, b = 0xffa04e67b3c95d86, 2**64
 *    m = a*b**2 - 1
 *    print(hex(m))
 *    print(sympy.isprime(m), sympy.n_order(b, m) / m)
 *    x = b**2 + b*0x87654321 + 0x12345678
 *    mul = pow(b, -1, m)
 *    print("mul: ", hex(mul))
 *    for i in range(1000000):
 *        x = (mul * x) % m
 *    for i in range(20):
 *        print("--->", hex((x // 2**64) % 2**64), hex(x))
 *        x = (mul * x) % m
 *
 * References:
 *
 * 1. Sebastiano Vigna. MWC192. https://prng.di.unimi.it/MWC192.c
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

#define PRNG_NAME "mwc192"

/**
 * The state must be initialized so that 0 < c < MWC_A2 - 1.
 * For simplicity, we suggest to set c = 1 and x, y to a 128-bit seed.
 */
typedef struct {
    uint64_t x; ///< x_{n-2}
    uint64_t y; ///< x_{n-1}
    uint64_t c; ///< carry
} prng_state_t;

#define MWC_A2 0xffa04e67b3c95d86

/**
 * MWC192 PRNG implementation.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t result = obj->y;
    // muladd128() returns the high bits, and puts the low bits in the last param
    const uint64_t t      = unsigned_muladd128(MWC_A2, obj->x, obj->c, &obj->c);

    obj->x = obj->y;
    obj->y = t;
    // C is set to the lower bits in the muladd128() above

    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

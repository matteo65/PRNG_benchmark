/**
 * prng_mwc256.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC256 - 256-bit PRNG based on MWC method.
 * Multiply-with-carry PRNG with a period about 2^255.
 * Passes SmallCrush, Crush and BigCrush tests. MWC is a special
 * form of the linear congruential generator with prime m, see
 * the next Python script that generates the test vectors:
 *
 *    import sympy
 *    a, b = 0xfff62cf2ccc0cdaf, 2**64
 *    m = a*b**3 - 1
 *    print(hex(m))
 *    print(sympy.isprime(m), sympy.n_order(b, m) / m)
 *    x = b**3 + 2*b**2 + b*0x87654321 + 0x12345678
 *    mul = pow(b, -1, m)
 *    print("mul: ", hex(mul))
 *    for i in range(1000000):
 *        x = (mul * x) % m
 *    for i in range(20):
 *        print("--->", hex((x // 2**128) % 2**64), hex(x))
 *        x = (mul * x) % m
 *
 * The memory layout of PRNG state is reversed in comparison to the
 * original implemenation by S.Vigna: it improves performance for the
 * "function call" scenario.
 *
 * References:
 *
 * 1. Sebastiano Vigna. MWC256. https://prng.di.unimi.it/MWC256.c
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

#define PRNG_NAME "mwc256"

/**
 * MWC256 state.
 * The state must be initialized so that 0 < c < MWC_A3 - 1.
 * For simplicity, we suggest to set c = 1 and x, y, z to a 192-bit seed.
 */
typedef struct {
    uint64_t x[3]; ///< (x_{n-1}, x_{n-2}, x_{n-3})
    uint64_t c;    ///< carry
} prng_state_t;

#define MWC_A3 0xfff62cf2ccc0cdaf

/**
 * MWC256 PRNG implementation.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t result = obj->x[0];
    // lo/&obj->c - lower/higher 64 bits of the 128-bit result
    const uint64_t lo = unsigned_muladd128(MWC_A3, obj->x[2], obj->c, &obj->c);
    obj->x[2] = obj->x[1];
    obj->x[1] = obj->x[0];
    obj->x[0] = lo;
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x[0] = 0x123456789ABCDEFull;
    obj->x[1] = 0x987654321FEDCBAull;
    obj->x[2] = 0xABCDEF123456789ull;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

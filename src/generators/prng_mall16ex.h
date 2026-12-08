/**
 * prng_mall16ex.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of 16-bit "mother-of-all" PRNG by G. Marsaglia.
 * The modification was made by A.L. Voskov and include the
 * next changes:
 *
 * 1. Improved multiplier in the second component (so the modulus is prime
 *    now)
 * 2. Output scrambler that hides some linear defects due to a very small
 *    base value (2^16).
 *
 * References:
 *
 * 1. G. Marsaglia. Yet another PRNG. 01-AUG-1994.
 *    https://groups.google.com/g/sci.stat.math/c/p7aLW3TsJys
 * 2. M. Goresky, A. Klapper. Efficient multiply-with-carry random number
 *    generators with maximal period // ACM Trans. Model. Comput. Simul. 2003.
 *    V. 13. N 4. P. 310-321. https://doi.org/10.1145/945511.945514
 *
 * Improved modification with an output function (scrambler):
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

#define PRNG_NAME "mall16ex"

/**
 * 16-bit "Mother-of-all" PRNG state.
 */
typedef struct {
    uint16_t m1[10]; ///< (c, x_{n-1}, x_{n-2}, ...)
    uint16_t m2[10]; ///< (c, x_{n-1}, x_{n-2}, ...)
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    uint16_t *m1 = obj->m1, *m2 = obj->m2;
    // Move elements 1 to 8 to 2 to 9
    for (size_t i = 1; i < 9; i++) { m1[i + 1] = m1[i]; }
    for (size_t i = 1; i < 9; i++) { m2[i + 1] = m2[i]; }
    // PRNG iteration
    uint32_t num1 = (uint32_t) ((uint32_t)m1[0] + // Carry
        1941UL*m1[2] + 1860UL*m1[3] + 1812UL*m1[4] + 1776UL*m1[5] +
        1492UL*m1[6] + 1215UL*m1[7] + 1066UL*m1[8] + 12013UL*m1[9]);
    uint32_t num2 = (uint32_t) ((uint32_t)m2[0] + // Carry
        1111UL*m2[2] + 2222UL*m2[3] + 3333UL*m2[4] + 4444UL*m2[5] + 
        5555UL*m2[6] + 6666UL*m2[7] + 7777UL*m2[8] + 10261UL*m2[9]); // 9272
    // Calculate new carries/values pairs
    m1[0] = (uint16_t) (num1 >> 16); m1[1] = (uint16_t) (num1 & 0xFFFFU);
    m2[0] = (uint16_t) (num2 >> 16); m2[1] = (uint16_t) (num2 & 0xFFFFU);
    // Concatenate the 32-bit output
    uint32_t out = ((uint32_t)m1[1] << 16) | (uint32_t)m2[1];
    out = out ^ rotl32(out, 7) ^ rotl32(out, 23); // Our experimental mixer
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->m1[0] = 0xAB;
    obj->m2[0] = 0xCD;
    for (int i = 1; i < 10; i++) {    
        const uint32_t s = 0x12345678;
        obj->m1[i] = (uint16_t) s;
        obj->m1[i] = (uint16_t) (s >> 16);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

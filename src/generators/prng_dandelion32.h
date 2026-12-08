/**
 * prng_dandelion32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * dandelion32 is a xorshift-like LFSR that uses arithmetic right shift
 * and a non-bijective output scrambler.
 * This PRNG was designed by Aaron Pribadi. It uses the next
 * transition function and the next output function `F(x, y)`:
 *
 * - `T(x, y) = (y ^ lsl(x, sh1), x ^ asr(y, sh2)`
 * - `F(x, y) = ((x*x) % 2**32) + y) ^ ((x*x) // 2**32)`
 *
 * It has a proven period of \f$ 2^{32} - 1 \f$. Note: it also uses
 * an implementation defined behaviour of the `>>` operator for the signed
 * integers, but it is almost always implemented as an arithmetic shift.
 *
 * References:
 *
 * - https://github.com/apribadi/dandelion
 *
 * About shifts: `(5, 3)` or `(7, 6)` pairs are possible, but the first one
 * is better from the viewpoint of Hamming weights distribution
 * (`hamming_distr` test).
 *
 * WARNING! The period is too small for any serious use. So its made just as
 * scaled down "toy" version of dandelion64/128.
 *
 * parameters for the "toy" 16-bit version were found by A.L. Voskov
 *
 * Reentrant portable C99 implementation:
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

#define PRNG_NAME "dandelion32"

/**
 * Dandelion64 PRNG state.
 */
typedef struct {
    uint16_t x;
    uint16_t y;
} prng_state_t;

static inline uint16_t get_bits16_raw(prng_state_t *obj)
{
    const uint16_t x = obj->x, y = obj->y;
    obj->x = (uint16_t) (y ^ (x << 5));
    obj->y = (uint16_t) (x ^ (uint16_t) ((int16_t) y >> 3));
    const uint32_t xsq = (uint32_t) x * (uint32_t) x;
    const uint16_t hi = (uint16_t) (xsq >> 16), lo = (uint16_t) xsq;
    return (uint16_t) ((lo + y) ^ hi);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = get_bits16_raw(obj);
    const uint32_t lo = get_bits16_raw(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s = 0x123456789ABCDEFull;
    obj->x = (uint16_t) s;
    obj->y = (uint16_t) (s >> 16);
    if (obj->x == 0 && obj->y == 0) {
        obj->x = 0xDEAD;
        obj->y = 0x1234;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_dandelion64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * dandelion64 is a xorshift-like LFSR that uses arithmetic right shift
 * and a non-bijective output scrambler.
 * This PRNG was designed by Aaron Pribadi. It uses the next
 * transition function and the next output function `F(x, y)`:
 *
 * - `T(x, y) = (y ^ lsl(x, sh1), x ^ asr(y, sh2)`
 * - `F(x, y) = ((x*x) % 2**32) + y) ^ ((x*x) // 2**32)`
 *
 * It has a proven period of \f$ 2^{64} - 1 \f$. Note: it also uses
 * an implementation defined behaviour of the `>>` operator for the signed
 * integers, but it is almost always implemented as an arithmetic shift.
 *
 * References:
 *
 * - https://github.com/apribadi/dandelion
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

#define PRNG_NAME "dandelion64"

/**
 * Dandelion64 PRNG state.
 */
typedef struct {
    uint32_t x;
    uint32_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x = obj->x, y = obj->y;
    obj->x = y ^ (x << 10);
    obj->y = x ^ (uint32_t) ((int32_t) y >> 7);
    const uint64_t xsq = (uint64_t) x * (uint64_t) x;
    const uint32_t hi = (uint32_t) (xsq >> 32), lo = (uint32_t) xsq;
    return (lo + y) ^ hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->x, &obj->y);
    if (obj->x == 0 && obj->y == 0) {
        obj->x = 0xDEADBEEF;
        obj->y = 0x12345678;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

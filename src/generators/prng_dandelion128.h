/**
 * prng_dandelion128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * dandelion128 is a xorshift-like LFSR that uses arithmetic right shift
 * and a non-bijective output scrambler.
 * This PRNG was designed by Aaron Pribadi. It uses the next
 * transition function and the next output function `F(x, y)`:
 *
 * - `T(x, y) = (y ^ lsl(x, sh1), x ^ asr(y, sh2)`
 * - `F(x, y) = ((x*x) % 2**64) + y) ^ ((x*x) // 2**64)`
 *
 * It has a proven period of \f$ 2^{128} - 1 \f$. Note: it also uses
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

#define PRNG_NAME "dandelion128"

typedef struct {
    uint64_t x;
    uint64_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x = obj->x, y = obj->y;
    obj->x = y ^ (x << 7);
    obj->y = x ^ (uint64_t) ((int64_t) y >> 4);
    uint64_t hi, lo;
    lo = unsigned_mul128(x, x, &hi);
    return (lo + y) ^ hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    if (obj->x == 0 && obj->y == 0) {
        obj->x = 0xDEADBEEF12345678;
        obj->y = 0x12345678DEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

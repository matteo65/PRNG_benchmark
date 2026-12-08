/**
 * prng_xorrot512mrt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A xorshift-style LFSR that has the \f$2^{512} - 1\f$ period.
 * It is a scrambled version xorrot512mrt
 *
 * The algorithm is designed by A.L. Voskov.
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

#define PRNG_NAME "xorrot512mrt"

typedef struct {
    uint64_t x[8];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const int a = 15, b = 27, c = 46;
    const uint64_t x0 = obj->x[0], x7 = obj->x[7];
    uint64_t out = rotl64(6906969069U * x0, 11);
    out += (out * out | 0x40000005);
    obj->x[0] = x0 ^ obj->x[1];
    obj->x[1] = obj->x[2];
    obj->x[2] = obj->x[3];
    obj->x[3] = obj->x[4];
    obj->x[4] = obj->x[5];
    obj->x[5] = obj->x[6];
    obj->x[6] = x0 ^ x7;
    obj->x[7] = (x0 << a) ^ obj->x[6] ^ rotl64(x7, b) ^ rotl64(x7, c);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    for (int i = 0; i < 8; i++) {
        obj->x[i] = 0x123456789ABCDEFull;
    }
    if (obj->x[0] == 0) {
        obj->x[0] = 0x123456789ABCDEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

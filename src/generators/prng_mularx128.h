/**
 * prng_mularx128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple counter-based generator that passes `full` battery and
 * 64-bit birthday paradox test(?).
 *
 * References:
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

#define PRNG_NAME "mularx128"

/**
 * Mularx128 PRNG state.
 */
typedef struct {
    uint64_t x[2];
    uint64_t out[2];
    int pos;
} prng_state_t;

static inline void mulbox128(uint64_t *v, int i, int j, uint64_t mul, int r1, int r2)
{
    uint64_t mul0_high;
    v[i] = (v[i] ^ v[j]);
    v[i] = unsigned_mul128(mul, v[i], &mul0_high);
    v[j] ^= mul0_high;

    v[i] = v[i] + rotl64(v[j], r1);
    v[j] = v[j] + rotl64(v[i], r2);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    if (obj->pos == 2) {
        obj->pos = 0;
        for (int i = 0; i < 2; i++) {
            obj->out[i] = obj->x[i];
        }
        mulbox128(obj->out, 0, 1, 0xA3E354DF79256E37, 40, 36); // Round 1
        mulbox128(obj->out, 1, 0, 0xB3F67E79490FFABB, 25, 9);
        mulbox128(obj->out, 0, 1, 0xA3E354DF79256E37, 40, 36); // Round 2
        mulbox128(obj->out, 1, 0, 0xB3F67E79490FFABB, 25, 9);
        obj->x[0]++;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->pos = 2;
    obj->x[0] = 0;
    obj->x[1] = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

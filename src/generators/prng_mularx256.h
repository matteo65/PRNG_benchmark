/**
 * prng_mularx256.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple counter-based generator that passes `full` battery and
 * 64-bit birthday paradox test.
 *
 * PractRand 0.94: >= 32 TiB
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

#define PRNG_NAME "mularx256"

/**
 * Mularx256 PRNG state.
 */
typedef struct {
    uint64_t x[4];
    uint64_t out[4];
    int pos;
} prng_state_t;

static inline void mulbox128(uint64_t *v, int i, int j, uint64_t mul, int r1, int r2)
{
    uint64_t mul0_high;
    v[i] = unsigned_mul128(mul, (v[i] ^ v[j]), &mul0_high);
    v[j] ^= mul0_high;
    v[j] = v[j] + rotl64(v[i], r1); // Slightly different from mulbox for
    v[i] = v[i] + rotl64(v[j], r2); // mularx128
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    if (obj->pos == 4) {
        obj->pos = 0;
        for (int i = 0; i < 4; i++) {
            obj->out[i] = obj->x[i];
        }
        // Round 1 (fails PractRand 0.94 at 4 GiB)
        mulbox128(obj->out, 0, 1, 0x8A86E64ACEA02AFB,  6, 43);
        mulbox128(obj->out, 2, 3, 0x8A86E64ACEA02AFB,  6, 43);
        mulbox128(obj->out, 1, 2, 0x8A86E64ACEA02AFB,  6, 43);
        mulbox128(obj->out, 3, 0, 0x8A86E64ACEA02AFB,  6, 43);
        // Round 2 (fails PractRand 0.94 at 4 GiB)
        mulbox128(obj->out, 0, 1, 0x43703AACE826543B, 28, 15);
        mulbox128(obj->out, 2, 3, 0x43703AACE826543B, 28, 15);
        mulbox128(obj->out, 1, 2, 0x43703AACE826543B, 28, 15);
        mulbox128(obj->out, 3, 0, 0x43703AACE826543B, 28, 15);
        obj->x[0]++;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->pos = 4;
    obj->x[0] = obj->x[1] = obj->x[2];
    obj->x[3] = 0;//0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

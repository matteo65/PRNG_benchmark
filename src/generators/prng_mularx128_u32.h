/**
 * prng_mularx128_u32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple counter-based generator that passes `full` battery and
 * 64-bit birthday paradox test(?).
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

#define PRNG_NAME "mularx128_u32"

/**
 * Mularx128 (32-bit version) PRNG state.
 */
typedef struct {
    union {
        uint32_t u32[4];
        uint64_t u64[2];
    } ctr;
    uint32_t out[4];
    int pos;
} prng_state_t;

static inline void mulbox64(uint32_t *v, int i, int j, uint32_t a, int r1, int r2)
{
    uint64_t mul = ((uint64_t) a) * (v[i] ^ v[j]);
    v[i] = (uint32_t) mul;
    v[j] ^= (uint32_t) (mul >> 32);
    v[j] = v[j] + rotl32(v[i], r1);
    v[i] = v[i] + rotl32(v[j], r2);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    if (obj->pos == 4) {
        obj->pos = 0;
        for (int i = 0; i < 4; i++) {
            obj->out[i] = obj->ctr.u32[i];
        }

        mulbox64(obj->out, 0, 1, 0xDCD34D59, 6, 2);
        mulbox64(obj->out, 2, 3, 0xDCD34D59, 6, 2);
        mulbox64(obj->out, 1, 2, 0xDCD34D59, 6, 2);
        mulbox64(obj->out, 3, 0, 0xDCD34D59, 6, 2);

        mulbox64(obj->out, 0, 1, 0xF22B8767, 24, 23);
        mulbox64(obj->out, 2, 3, 0xF22B8767, 24, 23);
        mulbox64(obj->out, 1, 2, 0xF22B8767, 24, 23);
        mulbox64(obj->out, 3, 0, 0xF22B8767, 24, 23);

        obj->ctr.u64[0]++;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->pos = 4;
    obj->ctr.u64[0] = 0;
    obj->ctr.u64[1] = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

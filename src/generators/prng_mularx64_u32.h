/**
 * prng_mularx64_u32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple counter-based generator that passes `full` battery and
 * 64-bit birthday paradox test.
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

#define PRNG_NAME "mularx64_u32"

/**
 * Mularx64 PRNG state.
 */
typedef struct {
    union {
        uint32_t u32[2];
        uint64_t u64;
    } ctr;
    union {
        uint32_t u32[2];
        uint64_t u64;
    } out;
} prng_state_t;

static inline void mulbox64(uint32_t *v, int i, int j, uint32_t a, int r1, int r2)
{
    uint64_t mul = ((uint64_t) a) * (v[i] ^ v[j]);
    v[i] = (uint32_t) mul;
    v[j] ^= (uint32_t) (mul >> 32);
    v[i] = v[i] + rotl32(v[j], r1);
    v[j] = v[j] + rotl32(v[i], r2);    
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    obj->ctr.u64++;
    obj->out.u64 = obj->ctr.u64;

    mulbox64(obj->out.u32, 0, 1, 0xD7474D0B, 30, 6); // Round 1
    mulbox64(obj->out.u32, 0, 1, 0xE293A7BD, 26, 23);
    mulbox64(obj->out.u32, 0, 1, 0xD7474D0B, 30, 6); // Round 2
    mulbox64(obj->out.u32, 0, 1, 0xE293A7BD, 26, 23);

    return obj->out.u64;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->ctr.u64 = 0x12345678;
    obj->out.u64 = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

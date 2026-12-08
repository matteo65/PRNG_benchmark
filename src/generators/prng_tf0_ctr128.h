/**
 * prng_tf0_ctr128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * tf0_ctr128 is a simple counter-based PRNG that was designed
 * for an easy memorization.
 * - coll64dec: >= 16 TiB (8 GiB RAM buffer)
 * - PractRand 0.96: ctr[1]++ >= 2 TiB; SmallCrush/Crush/BigCrush (IL)
 * - PractRand 0.96: ctr[0]++ >= 8 TiB; SmallCrush/Crush/BigCrush (IL)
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

#define PRNG_NAME "tf0_ctr128"

typedef struct {
    uint64_t ctr[2];
    uint64_t out[2];
    size_t pos;
} prng_state_t;

static inline void lcg_round(prng_state_t *obj)
{
    const uint64_t a = 18000690696906969069U, inc = 0xCAFEBABEDEADBEEFU;
    // x = (a*x + inc) % 2**128
    uint64_t mul0_high;
    obj->out[0] = unsigned_muladd128(a, obj->out[0], inc, &mul0_high);
    obj->out[1] = a * obj->out[1] + mul0_high;
    // x = x ^ (x >> 64)
    obj->out[0] ^= obj->out[1];
}

static inline void ctr_round(prng_state_t *obj)
{
    // Klimov-Shamir T-function
    uint64_t lo = obj->out[0], hi = obj->out[1];
    umuladd_128x128p64w(obj->out[1], obj->out[0], &hi, &lo, 0);
    lo |= (1ULL << 62) + 5ULL;
    unsigned_add128(&hi, &lo, obj->out[0]); hi += obj->out[1];
    // x = x ^ (x >> 64); swap
    obj->out[0] = hi; obj->out[1] = hi ^ lo;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == 2) {
        obj->out[0] = obj->ctr[0];
        obj->out[1] = obj->ctr[1];
        lcg_round(obj);
        ctr_round(obj);
        // Counter increment
        obj->ctr[0]++;
        obj->pos = 0;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->ctr[0] = 0;//0x123456789ABCDEFull;
    obj->ctr[1] = 0;//0x987654321FEDCBAull;
    obj->pos = 2;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

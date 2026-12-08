/**
 * prng_mwc64x_u31.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC64X - a 31-bit modification of the MWC64X generator.
 * Uses the `(x ^ c) << 1` output function instead of `(x ^ c)`.
 * Designed for testing the `--filter=uint31` mode, passes PractRand at least
 * up to 8 TiB.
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

#define PRNG_NAME "mwc64x_u31"

/**
 * MWC64X state.
 */
typedef struct {
    uint64_t data;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t A0 = 0xff676488; // 2^32 - 10001272
    uint32_t c = (uint32_t) (obj->data >> 32);
    uint32_t x = (uint32_t) (obj->data & 0xFFFFFFFF);
    obj->data = A0 * x + c;
    const uint32_t out = (x ^ c) << 1;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    // Seeding: prevent (0,0) and (?,0xFFFF)
    do {
        obj->data = 0x123456789ABCDEFull << 1;
    } while (obj->data == 0);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

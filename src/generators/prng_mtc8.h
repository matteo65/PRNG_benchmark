/**
 * prng_mtc8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A very fast multiplication-based chaotic PRNG by Chris Doty-Humphrey.
 * Note: the parameters of 16-bit version were not published by the
 * author. They were tuned by A.L. Voskov using PractRand 0.94 and Knuth's
 * spectral test for the multiplier. References:
 *
 * 1. https://sourceforge.net/p/pracrand/discussion/366935/thread/f310c67275/
 *
 * This MTC16 version fails PractRand 0.94 at 512 GiB (stdin32) or
 * at 256 GiB (stdin16).
 *
 * the author of PractRand.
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

#define PRNG_NAME "mtc8"

/**
 * MTC8 generator state.
 */
typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t ctr;
} prng_state_t;

static inline uint8_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint8_t old = (uint8_t) (obj->a + obj->b);
    obj->a = (uint8_t) ((obj->b * 123u) ^ ++obj->ctr);
    obj->b = rotl8(old, 3);
    return obj->a;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = prng_state_t_get_bits(obj);
    }
    return out.u32;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->a   = seed & 0xFF;
    obj->b   = (seed >> 8) & 0xFF;
    obj->ctr = (seed >> 16) & 0xFF;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

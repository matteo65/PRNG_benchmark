/**
 * prng_mtc16.h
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

#define PRNG_NAME "mtc16"

/**
 * MTC16 generator state.
 */
typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t ctr;
} prng_state_t;

static inline uint64_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t old = (uint16_t) (obj->a + obj->b);
    obj->a = (uint16_t) ( (obj->b * 62317u) ^ ++obj->ctr );
    obj->b = rotl16(old, 10);
    return obj->a;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = (uint32_t) prng_state_t_get_bits(obj);
    const uint32_t lo = (uint32_t) prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->a   = seed & 0xFFFF;
    obj->b   = (seed >> 16) & 0xFFFF;
    obj->ctr = (seed >> 32) & 0xFFFF;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

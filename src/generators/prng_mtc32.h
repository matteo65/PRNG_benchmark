/**
 * prng_mtc32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A very fast multiplication-based chaotic PRNG by Chris Doty-Humphrey.
 * References:
 *
 * 1. https://sourceforge.net/p/pracrand/discussion/366935/thread/f310c67275/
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

#define PRNG_NAME "mtc32"

/**
 * Middle-square Weyl sequence PRNG state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint32_t old = obj->a + obj->b;
    obj->a = (obj->b * 1566083941u) ^ ++obj->ctr;
    obj->b = rotl32(old, 13);
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x12345678;
    obj->b = 0x87654321;
    obj->ctr = 0xABCDEF98;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_mtc64hi.h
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

#define PRNG_NAME "mtc64hi"

/**
 * Middle-square Weyl sequence PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t hi, old;
    old = unsigned_mul128(obj->a, 0x9e3779b97f4a7c15ull, &hi);
    obj->a = hi ^ obj->b;
    obj->b = old + ++obj->ctr;
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->ctr = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

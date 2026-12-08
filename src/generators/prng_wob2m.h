/**
 * prng_wob2m.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * WOB2M ("Wrangler Of Bits, 2 mixing variables, with Multiply")
 * is a nonlinear PNG suggested by Bob Jenkins (aka Robert J. Jenkins Jr.) 
 * This nonlinear generator has a period not shorter than 2^64
 * and 192 bits of state. It passes `express`, `brief`, `default`, `full`
 *
 * Reference: https://burtleburtle.net/bob/rand/wob.html
 * Robert J. Jenkins Jr.)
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

#define PRNG_NAME "wob2m"

/**
 * WOB2M PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t count;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t temp = obj->a + obj->count++;
    obj->a = obj->b + rotl64(temp, 12);
    obj->b = 0x0581af43eb71d8b3U * temp ^ rotl64(obj->a, 28);
    return obj->b;
}

/**
 * Initialized a generator: loads seeds to its nonlinear part and
 * makes 10 steps for its warm-up.
 * @param obj The generator to be initialized
 * @param s0  Seed 0, arbitrary.
 * @param s1  Seed 1, arbitrary.
 */
static void prng_state_t_init(prng_state_t *obj, uint64_t s0, uint64_t s1)
{
    obj->a = s0;
    obj->b = s1;
    obj->count = (uint64_t) -10;
    for (int i = 0; i < 10; i++) {
        prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s0 = 0x123456789ABCDEFull;
    const uint64_t s1 = 0x987654321FEDCBAull;
    prng_state_t_init(obj, s0, s1);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

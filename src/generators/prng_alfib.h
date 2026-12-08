/**
 * prng_alfib.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A shared library that implements the additive
 * Lagged Fibbonaci generator \f$ LFib(2^{64}, 607, 273, +) \f$.
 * It uses the next recurrent formula:
 * \f[
 * X_{n} = X_{n - 607} + X_{n - 273}
 * \f]
 * and returns ALL 64 bits. The initial values in the ring buffer are filled
 * by the 64-bit PCG generator.
 *
 * Fails birthday spacings and gap tests, the lowest bit has low linear
 * complexity.
 * 
 * Sources of parameters:
 *
 * 1. https://www.boost.org/doc/libs/master/boost/random/lagged_fibonacci.hpp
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

#define PRNG_NAME "alfib"

#define LFIB_A 607
#define LFIB_B 273

typedef struct {
    uint64_t U[LFIB_A + 1]; ///< Ring buffer (U[0] is not used)
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = obj->U[obj->i] + obj->U[obj->j];
    obj->U[obj->i] = x;
    if(--obj->i == 0) obj->i = LFIB_A;
    if(--obj->j == 0) obj->j = LFIB_A;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t k = 1; k <= LFIB_A; k++) {
    state += k;
        obj->U[k] = pcg_bits64(&state);
    }
    obj->i = LFIB_A; obj->j = LFIB_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

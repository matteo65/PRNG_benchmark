/**
 * prng_r1279.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of XOR-based lagged Fibbonaci generator
 * \f$ LFib(2^{32}, 1279, 1063 ) \f$.
 * It uses the next recurrent formula:
 * \f[
 * X_{n} = X_{n - 1279} XOR X_{n - 1063}
 * \f]
 *
 * This generator fails gap test, linear complexity and matrix rank tests.
 * Similar generators caused problems in 2D Ising model computation by
 * Monte-Carlo method. So it mustn't be used as a general purpose generator.
 * 
 * References:
 *
 * 1. https://doi.org/10.1016/j.cpc.2007.10.002
 * 2. https://doi.org/10.1103/PhysRevLett.69.3382
 * 3. https://doi.org/10.1103/PhysRevE.52.3205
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

#define PRNG_NAME "r1279"

#define RGEN_A 1279
#define RGEN_B 1063

typedef struct {
    uint32_t x[RGEN_A + 1]; ///< Ring buffer (u[0] is not used)
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x = obj->x[obj->i] ^ obj->x[obj->j];
    obj->x[obj->i] = x;
    if (--obj->i == 0) obj->i = RGEN_A;
    if (--obj->j == 0) obj->j = RGEN_A;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t k = 1; k <= RGEN_A; k++) {
    state += k; 
        obj->x[k] = (uint32_t) pcg_bits64(&state);
    }
    obj->i = RGEN_A; obj->j = RGEN_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

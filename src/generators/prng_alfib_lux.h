/**
 * prng_alfib_lux.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A shared library that implements the additive
 * Lagged Fibbonaci generator \f$ LFib(2^{32}, 100, 37, +)[100,1009] \f$.
 * It uses the next recurrent formula:
 * \f[
 * X_{n} = X_{n - 100} + X_{n - 37}
 * \f]
 * and returns ALL 32 bits. The initial values in the ring buffer are filled
 * by the 64-bit PCG generator.
 *
 * Sources of parameters:
 *
 * 1. TAOCP2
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

#define PRNG_NAME "alfib_lux"

#define LFIB_TOTAL 1009
#define LFIB_A 100
#define LFIB_B 37

typedef struct {
    uint32_t x[LFIB_A];
    int i;
    int j;
    int pos;
} prng_state_t;

static inline uint64_t prng_state_t_get_bits(prng_state_t *obj)
{
    uint32_t x = obj->x[obj->i] + obj->x[obj->j];
    obj->x[obj->i] = x;
    if (++obj->i == LFIB_A) obj->i = 0;
    if (++obj->j == LFIB_A) obj->j = 0;
    return x;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint32_t x = (uint32_t) prng_state_t_get_bits(obj);
    if (++obj->pos == LFIB_A) {
        for (int i = 0; i < LFIB_TOTAL - LFIB_A; i++) {
            (void) prng_state_t_get_bits(obj);
        }
        obj->pos = 0;
    }
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (int k = 0; k < LFIB_A; k++) {
    state += k;  
        obj->x[k] = (uint32_t) pcg_bits64(&state);
    }
    obj->i = 0; obj->j = LFIB_A - LFIB_B;
    obj->pos = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

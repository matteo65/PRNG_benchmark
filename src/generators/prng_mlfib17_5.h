/**
 * prng_mlfib17_5.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A shared library that implements the multiplicative
 * Lagged Fibbonaci generator \f$ LFib(2^{64}, 17, 5, *) \f$.
 * It uses the next recurrent formula:
 * \f[
 * X_{n} = X_{n - 17} * X_{n - 5} \mathop{\mathrm{mod}} 2^{64}
 * \f]
 * and returns the higher 32 bits The initial values in the ring buffer
 * are filled by the 64-bit PCG generator. Lower 32 bits of this PRNG
 * have bad quality because of all numbers are odd; that causes biases
 * in lower bits distribution.
 *
 * Passes BigCrush.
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

#define PRNG_NAME "mlfib17_5"

#define LFIB_A 17
#define LFIB_B 5

/**
 * LFIB(LFIB_A, LFIB_B, *) PRNG state.
 */
typedef struct {
    uint64_t U[LFIB_A + 1]; ///< Ring buffer (only values 1..17 are used)
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x = obj->U[obj->i] * obj->U[obj->j];
    obj->U[obj->i] = x;
    if (--obj->i == 0) obj->i = LFIB_A;
    if (--obj->j == 0) obj->j = LFIB_A;
    return x >> 32;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t k = 1; k <= LFIB_A; k++) {
    state += k;
        obj->U[k] = pcg_bits64(&state) | 0x1; // Must be ODD!
    }
    obj->i = LFIB_A; obj->j = LFIB_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_mwc4159_u64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 64-bit MWC generator with large lag (64) and base 2^64 - 1.
 * Has period around 2^4159 (~2^{4158.946}).
 * See mwc2110_u64 source code for Python 3.x script for multipliers
 * search!
 *
 * Note: both \f$ m \f$ and all \f$ m - 1 \f$ cofactors were proven to be prime
 * by means of Primo 4.3.3, see the misc/mwc2110_cert directory.
 *
 * Possible candidate for lag32: 15749752082985278118 0xda925c12dece5aa6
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

#define PRNG_NAME "mwc4159_u64"

#define MWC4159_LAG 64

/**
 * MWC4159-u64 PRNG state.
 */
typedef struct {
    uint64_t x[MWC4159_LAG]; ///< Generated values
    uint64_t c; ///< Carry
    unsigned int pos; ///< Current position in the buffer
} prng_state_t;

static inline void prng_state_t_fill_buffer(prng_state_t *obj)
{
    static const uint64_t MWC_A = 0xf6a64c36f2d94699U;
    for (int i = 0; i < MWC4159_LAG; i++) {
        obj->x[i] = unsigned_muladd128(MWC_A, obj->x[i], obj->c, &obj->c);
    }
}

static inline uint64_t tf0sc_next(uint64_t *state)
{
    *state += *state * *state | 0x40000005;
    uint64_t u = *state ^ (*state >> 32);
    u *= 6906969069U;
    u = u ^ rotl64(u, 17) ^ rotl64(u, 53);
    return u;
}

static void prng_state_t_init(prng_state_t *obj, const uint64_t seed[2])
{
    obj->pos = MWC4159_LAG;
    obj->c = 1234567890U; // Must be less than the multiplier
    uint64_t st0 = seed[0], st1 = seed[1];
    for (int i = 0; i < MWC4159_LAG; i++) {
        obj->x[i] = tf0sc_next(&st0);
        obj->x[i] += tf0sc_next(&st1);
    }
    // Warmup
    for (int i = 0; i < MWC4159_LAG; i++) {
        prng_state_t_fill_buffer(obj);
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == MWC4159_LAG) {
        prng_state_t_fill_buffer(obj);
        obj->pos = 0;
    }
    return obj->x[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed[2];
    seed[0] = 0x123456789ABCDEFull;
    seed[1] = 0x987654321FEDCBAull;
    prng_state_t_init(obj, seed);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

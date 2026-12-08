/**
 * prng_mwc2110_u64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 64-bit MWC generator with large lag (32) and base 2^64 - 1.
 * Has period around 2^2110.
 *
 * Note: both \f$ m \f$ and all \f$ m - 1 \f$ cofactors were proven to be prime
 * by means of Primo 4.3.3, see the misc/mwc2110_cert directory.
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

#define PRNG_NAME "mwc2110_u64"

/**
 * MWC2110-u64 PRNG state.
 */
typedef struct {
    uint64_t x[32]; ///< Generated values
    uint64_t c; ///< Carry
    unsigned int pos; ///< Current position in the buffer
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->pos = 32;
    obj->c = 1234567890U; // Must be less than the multiplier
    for (int i = 0; i < 32; i++) {
        uint64_t u = seed ^ (seed >> 32);
        u *= 6906969069U;
        u = u ^ rotl64(u, 17) ^ rotl64(u, 53);
        seed += seed * seed | 0x40000005;
        obj->x[i] = u;
        if (obj->x[i] + 1 == 0) {
            obj->x[i] = 0;
        }
    }
}

static void prng_state_t_fill_buffer(prng_state_t *obj)
{
    static const uint64_t MWC_A = 0x4ef2ab6150c177ae;
    for (int i = 0; i < 32; i++) {
        // t = a*x + c = H*2**64 + L = H*b + (H + L) = H*b + (Shi*2**64 + Slo) =
        // = H*b + Shi*b + Shi + Slo
        // 1) (obj->c, t_lo) <- (H, L)
        uint64_t t_lo = unsigned_muladd128(MWC_A, obj->x[i], obj->c, &obj->c);
        // 2) (t_hi, t_lo) <- (Shi, Slo) <- (H + L)
        uint64_t t_hi = 0;
        unsigned_add128(&t_hi, &t_lo, obj->c);
        t_lo += t_hi; // 3) 
        obj->c += t_hi;
        obj->x[i] = t_lo;
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == 32) {
        prng_state_t_fill_buffer(obj);
        obj->pos = 0;
    }
    return obj->x[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_mwcsc_kiss96.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC generator taken from KISS96 generator (the version from
 * DIEHARD test suite) equipped with an output scrambler. Passes:
 * - `express`, `brief`, `default` and `full` batteries
 * - PractRand 0.94 at least for >= 2 TiB
 * This version of KISS generator was suggested by G.Marsaglia
 * and included in his DIEHARD test suite. It is a combined generator
 * made from 32-bit LCG ("69069"), xorshift32 and some generalized
 * multiply-with-carry PRNG:
 *
 * \f[
 * z_{n} = 2z_{n-1} + z_{n-2} + c_{n-1} \mod 2^{32}
 * \f]
 *
 * The algorithm for this MWC is taken from DIEHARD FORTRAN source code
 * and uses some bithacks to implement it without 64-bit data types.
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

#define PRNG_NAME "mwcsc_kiss96"

typedef struct {
    uint32_t z; ///< MWC state: value.
    uint32_t w; ///< MWC state: value.
    uint32_t c; ///< MWC state: carry.
} prng_state_t;

static inline void Mwcprng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->z = (uint32_t) (seed & 0xFFFFFFFF);
    obj->w = (uint32_t) (seed >> 32);
    obj->c = 1;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t m = 2U*(uint64_t)obj->w + (uint64_t)obj->z + (uint64_t)obj->c;
    obj->z = obj->w;
    obj->w = (uint32_t)m;
    obj->c = (uint32_t)(m >> 32);

    uint32_t out = obj->z + (obj->z * obj->z | 0x4005);
    out = out ^ rotl32(out, 7) ^ rotl32(out, 23);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    Mwcprng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

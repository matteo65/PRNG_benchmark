/**
 * prng_combo.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combined generator made from a tiny multiplicative lagged Fibonacci
 * generator and MWC generator with base 2^{16}.
 * This PRNG suggested by G. Marsaglia and implemented in the DIEHARD
 * test battery. It was manually converted from Fortran to C by Scott Nelson [1].
 * It uses the next recurrent formula:
 *
 * \f[
 * x_{n} = x_{n - 1} \cdot x_{n - 2} \mod 2^{32}
 * \f]
 *
 * \f[
 * y_{n} = 30903*y_{n - 1} + c_{n-1} \mod 2^{16}
 * \f]
 *
 * \f[
 * u_{n} = x_{n} + y_{n} \mod 2^{32}
 * \f]
 *
 * The period of the generator exceeds \f$ 2^{60} \f$ but it fails a lot of
 * used as a general purpose generator.
 * 
 * References:
 *
 * 1. http://www.helsbreth.org/random/rng_combo.html
 * 2. https://www.azillionmonkeys.com/qed/programming.html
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

#define PRNG_NAME "combo"

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->x = seed * 8u + 3u;
    obj->y = seed * 2u + 1u;
    obj->z = seed | 1u;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t v = obj->x * obj->y;
    obj->x = obj->y;
    obj->y = v;
    obj->z = (obj->z & 65535u) * 30903u + (obj->z >> 16);
    return obj->y + obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

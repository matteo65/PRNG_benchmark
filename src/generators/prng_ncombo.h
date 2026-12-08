/**
 * prng_ncombo.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combined generator made from a tiny multiplicative lagged Fibonacci
 * generator and MWC generator with base 2^{16}.
 * This PRNG suggested by G. Marsaglia and posted by Scott Nelson [1].
 * It uses the next recurrent formula:
 *
 * \f[
 * x_{n} = x_{n - 1} \cdot x_{n - 2} \mod 2^{32}
 * \f]
 *
 * \f[
 * y_{n} = y_{n - 3} - y_{n - 1} \mod 2^{32} - 5
 * \f]
 *
 * \f[
 * u_{n} = x_{n} - y_{n} \mod 2^{32}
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

#define PRNG_NAME "ncombo"

/**
 * NCOMBO combined generator state.
 */
typedef struct {
    uint32_t x[2]; ///< Multiplicative generator.
    uint32_t y[3]; ///< Subtractive generator.
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->x[0] = (uint32_t) ((seed & 0xFFFFFFFF) * 8u + 3u);
    obj->x[1] = (uint32_t) ((seed & 0xFFFFFFFF) * 2u + 1u);

    obj->y[0] = (uint32_t) (seed >> 32);
    obj->y[1] = 0xCAFEBABE;
    obj->y[2] = 0xDEADBEEF;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    // Multiplicative part
    const uint32_t v_mul = obj->x[0] * obj->x[1];
    obj->x[0] = obj->x[1];
    obj->x[1] = v_mul;
    // Subtractive part
    uint32_t v_sub = obj->y[0] - obj->y[2];
    if (obj->y[0] < obj->y[2]) {
        v_sub -= 5;
    }
    obj->y[0] = obj->y[1];
    obj->y[1] = obj->y[2];
    obj->y[2] = v_sub;
    // Combined output
    return v_mul - v_sub;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

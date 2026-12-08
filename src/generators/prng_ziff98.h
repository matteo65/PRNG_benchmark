/**
 * prng_ziff98.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of Ziff98 LFSR.
 * Has much better quality than R250 or R1279 but still fails the
 * linear complexity test for all bits.
 *
 * Uses the next recurrent relationship:
 *
 * \f[
 * x_{n} = x_{n - 471} \oplus x_{n - 1586} \oplus x_{n - 6988} \oplus x_{n - 9689)
 * \f]
 *
 * where \f$ x_i \f$ are 32-bit (or n-bit) words. It was proven by the PRNG
 * author [1] that it is equivalent to the 2-tap PRNG with decimation. This
 * technique was used in RANLUX for SWB generator and in TAOCP2 for LFIB
 * generator.
 *
 * References:
 *
 * 1. Ziff R.M. Four-tap shift-register-sequence random-number generators
 *    // Computers in Physics. 1998. V. 12. N 4. P.385-392.
 *    https://doi.org/10.1063/1.168692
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

#define PRNG_NAME "ziff98"

enum {
    Z98_BUFSIZE = 16384,
    Z98_MASK = 0x3FFF
};

/**
 * Ziff98 pseudorandom number generator state.
 * It is based on the next recurrent relations for the 32-bit words:
 *
 * \f[
 * x_{n} = x_{n - 471} \oplus x_{n - 1586} \oplus x_{n - 6988} \oplus x_{n - 9689)
 * \f]
 */
typedef struct {
    uint32_t x[Z98_BUFSIZE]; ///< Generator state.
    unsigned int pos; ///< Current position (for output).
} prng_state_t;

/**
 * Initialized the generator state.
 * @memberof prng_state_t
 */
static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    for (size_t i = 0; i < Z98_BUFSIZE; i++) {
        seed += i;
        obj->x[i] = (uint32_t) pcg_bits64(&seed);
    }
    obj->pos = 0;
}

/**
 * Generate a new pseudorandom number.
 * @memberof prng_state_t
 */
static inline uint32_t prng_state_t_get_bits(prng_state_t *obj)
{
    obj->pos++;
    return obj->x[obj->pos & Z98_MASK] =
        obj->x[(obj->pos - 471) & Z98_MASK] ^ 
        obj->x[(obj->pos - 1586) & Z98_MASK] ^ 
        obj->x[(obj->pos - 6988) & Z98_MASK] ^ 
        obj->x[(obj->pos - 9689) & Z98_MASK];
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return prng_state_t_get_bits(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

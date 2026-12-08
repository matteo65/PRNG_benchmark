/**
 * prng_ranrot_bi.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * RANROT_BI - a simple non-linear generator, it is not connected to
 * the classical RANROT by Agner Fog.
 * Fails `default` and `full` batteries:
 *
 * - `default`: Hamming weights based tests `hamming_distr`.
 * - `full` : also `hamming_ot_values`.
 *
 * This PRNG also fails PractRand 0.94 at 16 GiB sample (BCFN test based on
 * Hamming weights).
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * However this generator is interesting for checking tests that are aimed to
 * find biases in Hamming weights.
 *
 * The generator is taken from:
 *
 * - https://github.com/stolendata/ranrot_bi/blob/master/ranrot_bi.h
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

#define PRNG_NAME "ranrot_bi"

typedef struct {
    uint64_t hi;
    uint64_t lo;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->hi = ( obj->hi << 19 ) + ( obj->hi >> 23 );
    obj->lo = ( obj->lo << 29 ) + ( obj->lo >> 31 );

    obj->hi += obj->lo;
    obj->lo += obj->hi;

    return obj->hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->lo = 0x123456789ABCDEFull;
    obj->hi = ~obj->lo; // Replacement to random seed doesn't improve PRNG
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

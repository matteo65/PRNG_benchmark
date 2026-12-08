/**
 * prng_speck64_128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Speck64/128 CSPRNG cross-platform implementation for 64-bit
 * processors. Its period is \f$ 2^{129} \f$. Performance is about
 * 3.1 cpb on Intel(R) Core(TM) i5-11400H 2.70GHz.
 *
 * References:
 *
 * 1. Ray Beaulieu, Douglas Shors et al. The SIMON and SPECK Families
 *    of Lightweight Block Ciphers // Cryptology ePrint Archive. 2013.
 *    Paper 2013/404. https://ia.cr/2013/404
 * 2. Ray Beaulieu, Douglas Shors et al. SIMON and SPECK implementation guide
 *    https://nsacyber.github.io/simon-speck/implementations/ImplementationGuide1.1.pdf
 * 3. Colin Josey. Reassessing the MCNP Random Number Generator. Technical
 *    Report LA-UR-23-25111. 2023. Los Alamos National Laboratory (LANL),
 *    Los Alamos, NM (United States) https://doi.org/10.2172/1998091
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

#define PRNG_NAME "speck64_128"

#define NROUNDS 27

/**
 * Speck64/128 state.
 */
typedef struct {
    uint32_t ctr[2]; ///< Counter 
    uint32_t out[2]; ///< Output buffer
    uint32_t keys[NROUNDS]; ///< Round keys
} prng_state_t;

static inline void speck_round(uint32_t *x, uint32_t *y, const uint32_t k)
{
    *x = (rotr32(*x, 8) + *y) ^ k;
    *y = rotl32(*y, 3) ^ *x;
}

static void prng_state_t_init(prng_state_t *obj, const uint32_t *key)
{
    uint32_t a, b, c, d;
    obj->ctr[0] = 0;
    obj->ctr[1] = 0;
    if (key == NULL) {
        a = 0x12345678; b = 0x12345678;
        c = 0x87654321; d = 0x87654321;
    } else {
        a = key[0]; b = key[1]; c = key[2]; d = key[3];
    }
    for (size_t i = 0; i < NROUNDS; ) {
        obj->keys[i] = a; speck_round(&b, &a, (uint32_t) (i++));
        obj->keys[i] = a; speck_round(&c, &a, (uint32_t) (i++));
        obj->keys[i] = a; speck_round(&d, &a, (uint32_t) (i++));
    }
}

static inline void prng_state_t_block(prng_state_t *obj)
{
    obj->out[0] = obj->ctr[0];
    obj->out[1] = obj->ctr[1];
    for (size_t i = 0; i < NROUNDS; i++) {
        speck_round(&(obj->out[1]), &(obj->out[0]), obj->keys[i]);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, NULL);
}

/**
 * Speck64/128 implementation.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    prng_state_t_block(obj);
    if (++obj->ctr[0] == 0) ++obj->ctr[1];
    const uint64_t u0 = obj->out[0], u1 = obj->out[1];
    return u0 | (u1 << 32);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

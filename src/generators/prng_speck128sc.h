/**
 * prng_speck128sc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Speck128/128 CSPRNG cross-platform implementation for 64-bit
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
 * Rounds:
 *
 * - 8 rounds: passes `brief`, `default`, fails `full` (mainly `hamming_ot_long`)
 * - 9 rounds: passes `full` battery.
 *
 * - 8 rounds: passes SmallCrush, fails PractRand at 8 GiB
 * - 9 rounds: passes Crush and BigCrush, fails PractRand at ???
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

#define PRNG_NAME "speck128sc"

#define NROUNDS 32

/**
 * Speck128 state.
 */
typedef struct {
    uint64_t ctr[2]; ///< Counter
    uint64_t out[2]; ///< Output buffer
    uint64_t keys[NROUNDS]; ///< Round keys
    unsigned int pos;
} prng_state_t;

static inline void speck_round(uint64_t *x, uint64_t *y, const uint64_t k)
{
    *x = (rotr64(*x, 8) + *y) ^ k;
    *y = rotl64(*y, 3) ^ *x;
}

static void prng_state_t_init(prng_state_t *obj, const uint64_t *key)
{
    obj->ctr[0] = 0;
    obj->ctr[1] = 0;
    obj->keys[0] = key[0];
    obj->keys[1] = key[1];
    uint64_t a = obj->keys[0], b = obj->keys[1];
    for (size_t i = 0; i < NROUNDS - 1; i++) {
        speck_round(&b, &a, i);
        obj->keys[i + 1] = a;
    }    
    obj->pos = 2;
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
    uint64_t key[2];
    key[0] = 0x123456789ABCDEFull;
    key[1] = 0x987654321FEDCBAull;
    prng_state_t_init(obj, key);
}

/**
 * Speck128/128 implementation.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    
    if (obj->pos == 2) {
        prng_state_t_block(obj);
        if (++obj->ctr[0] == 0) obj->ctr[1]++;
        obj->pos = 0;
    }
    return obj->out[obj->pos++];
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_philox32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of Philox4x32x10 PRNG.
 * Philox PRNG is inspired by Threefish cipher but uses 64-bit
 * multiplication instead of cyclic shifts and uses reduced number of rounds.
 * Even 7 rounds is enough to pass BigCrush.
 *
 * References:
 *
 * 1. J. K. Salmon, M. A. Moraes, R. O. Dror and D. E. Shaw, "Parallel random
 *    numbers: As easy as 1, 2, 3," SC '11: Proceedings of 2011 International
 *    Conference for High Performance Computing, Networking, Storage and
 *    Analysis, Seattle, WA, USA, 2011, pp. 1-12.
 *    https://doi.org/10.1145/2063384.2063405.
 * 2. Random123: a Library of Counter-Based Random Number Generators
 *    https://github.com/girving/random123/blob/main/tests/kat_vectors
 * 3. Alich J., Eisenbarth T., Hadipour H. et al. Attacks and Remedies for
 *    Randomness in AI: Cryptanalysis of PHILOX and THREEFRY // Cryptology
 *    ePrint Archive, 2025. Paper 2025/2161. https://ia.cr/2025/2161
 *
 * R. O. Dror and D. E. Shaw.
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

#define PRNG_NAME "philox32"

#define Nw 4

///////////////////////////////////
///// Philox32 implementation /////
///////////////////////////////////

typedef struct {
    uint32_t key[Nw / 2]; ///< Key
    uint32_t ctr[Nw]; ///< Counter ("plain text")
    uint32_t out[Nw]; ///< Output buffer
    size_t pos;
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, const uint32_t *key)
{
    for (size_t i = 0; i < Nw; i++) {
        obj->ctr[i] = 0;
    }
    for (size_t i = 0; i < Nw / 2; i++) {
        obj->key[i] = key[i];
    }
    obj->pos = Nw;
}

static inline void philox_bumpkey(uint32_t *key)
{
    key[0] += 0x9E3779B9; // Golden ratio
    key[1] += 0xBB67AE85; // sqrt(3) - 1
}

static inline void philox_round(uint32_t *out, const uint32_t *key)
{
    const uint64_t mul0 = out[0] * 0xD2511F53ull;
    const uint64_t mul1 = out[2] * 0xCD9E8D57ull;
    const uint32_t hi0 = (uint32_t) (mul0 >> 32), lo0 = (uint32_t) mul0;
    const uint32_t hi1 = (uint32_t) (mul1 >> 32), lo1 = (uint32_t) mul1;
    out[0] = hi1 ^ out[1] ^ key[0]; out[1] = lo1;
    out[2] = hi0 ^ out[3] ^ key[1]; out[3] = lo0;
}

static void prng_state_t_block10(prng_state_t *obj)
{
    uint32_t key[Nw], out[Nw];
    for (size_t i = 0; i < Nw; i++) {
        out[i] = obj->ctr[i];
    }
    for (size_t i = 0; i < Nw / 2; i++) {
        key[i] = obj->key[i];
    }

    {                      philox_round(out, key); } // Round 0
    { philox_bumpkey(key); philox_round(out, key); } // Round 1
    { philox_bumpkey(key); philox_round(out, key); } // Round 2
    { philox_bumpkey(key); philox_round(out, key); } // Round 3
    { philox_bumpkey(key); philox_round(out, key); } // Round 4
    { philox_bumpkey(key); philox_round(out, key); } // Round 5
    { philox_bumpkey(key); philox_round(out, key); } // Round 6
    { philox_bumpkey(key); philox_round(out, key); } // Round 7
    { philox_bumpkey(key); philox_round(out, key); } // Round 8
    { philox_bumpkey(key); philox_round(out, key); } // Round 9

    for (size_t i = 0; i < Nw; i++) {
        obj->out[i] = out[i];
    }
}

static inline void prng_state_t_inc_counter(prng_state_t *obj)
{
    if (++obj->ctr[0] == 0) obj->ctr[1]++;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos >= Nw) {
        prng_state_t_inc_counter(obj);
        prng_state_t_block10(obj);
        obj->pos = 0;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    uint32_t k[Nw / 2];
    for (size_t i = 0; i < Nw / 2; i += 2) {
        seed64_to_2x32(&k[i], &k[i + 1]);
    }
    prng_state_t_init(obj, k);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

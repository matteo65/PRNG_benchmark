/**
 * prng_philox.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of Philox4x64x10 PRNG.
 * Philox PRNG is inspired by Threefish cipher but uses 128-bit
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

#define PRNG_NAME "philox"

#define Nw 4

/////////////////////////////////
///// Philox implementation /////
/////////////////////////////////

typedef struct {
    uint64_t key[Nw / 2]; ///< Key
    uint64_t ctr[Nw]; ///< Counter ("plain text")
    uint64_t out[Nw]; ///< Output buffer
    size_t pos;
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, const uint64_t *key)
{
    for (size_t i = 0; i < Nw / 2; i++) {
        obj->key[i] = key[i];
    }    
    for (size_t i = 0; i < Nw; i++) {
        obj->ctr[i] = 0;
    }
    obj->pos = Nw;
}

static inline void philox_bumpkey(uint64_t *key)
{
    key[0] += 0x9E3779B97F4A7C15ull; // Golden ratio
    key[1] += 0xBB67AE8584CAA73Bull; // sqrt(3) - 1
}

static inline void philox_round(uint64_t *out, const uint64_t *key)
{
    uint64_t hi0, lo0, hi1, lo1;
    lo0 = unsigned_mul128(out[0], 0xD2E7470EE14C6C93ull, &hi0);
    lo1 = unsigned_mul128(out[2], 0xCA5A826395121157ull, &hi1);
    out[0] = hi1 ^ out[1] ^ key[0]; out[1] = lo1;
    out[2] = hi0 ^ out[3] ^ key[1]; out[3] = lo0;
}

static void prng_state_t_block10(prng_state_t *obj)
{
    uint64_t key[Nw], out[Nw];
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
    uint64_t k[Nw / 2];
    for (size_t i = 0; i < Nw / 2; i++) {
        k[i] = 0x123456789ABCDEFull;
    }
    prng_state_t_init(obj, k);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

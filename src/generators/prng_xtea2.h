/**
 * prng_xtea2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An experimental modification of XTEA block cipher with 128-bit
 * block size and 128-bit key developed by Tom St Denis. Uses 32-bit words.
 *
 * Note:
 *
 * - 7 rounds - pass `express` and `brief` battery.
 * - 8 rounds - pass `default` battery.
 *
 * WARNING! No cryptoanalysis of this cipher was found in literature!
 * IT MUST NOT BE USED FOR ENCRYPTION!
 *
 * References:
 * 
 * 1. Tom St Denis. Extended TEA Algorithms. April 20th 1999.
 *    https://tomstdenis.tripod.com/xtea.pdf
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xtea2"

typedef struct {
    uint32_t ctr[4];
    uint32_t key[4];
    uint32_t out[4];
    int pos;
} prng_state_t;

static inline uint32_t xtea2_mix(uint32_t v, uint32_t sum, uint32_t rkey)
{
    return ((v << 4) ^ (v >> 5)) + sum + rotl32(rkey, v & 0x1F);
}

void prng_state_t_block(prng_state_t *obj)
{
    // Load and pre-white the registers
    uint32_t a = obj->ctr[0], b = obj->ctr[1] + obj->key[0];
    uint32_t c = obj->ctr[2], d = obj->ctr[3] + obj->key[1];
    uint32_t sum = 0;
    // Round functions
    for (int i = 0; i < 32; i++) {
        a += xtea2_mix(b, d ^ sum, obj->key[sum & 3]);
        sum += 0x9E3779B9;
        c += xtea2_mix(d, b ^ sum, obj->key[(sum >> 11) & 3]);
        // Rotate plaintext registers
        const uint32_t t = a;
        a = b; b = c; c = d; d = t;
    }
    // Store and post-white the registers
    obj->out[0] = a ^ obj->key[2]; obj->out[1] = b;
    obj->out[2] = c ^ obj->key[3]; obj->out[3] = d;
}

void prng_state_t_init(prng_state_t *obj, const uint32_t *key)
{
    for (size_t i = 0; i < 4; i++) {
        obj->ctr[i] = 0;
        obj->key[i] = key[i];        
    }
    prng_state_t_block(obj);
    obj->pos = 0;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == 4) {
        prng_state_t_block(obj);
        if (++obj->ctr[0] == 0) { obj->ctr[1]++; }
        obj->pos = 0;
    }
    return obj->out[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    uint32_t key[4];
    seeds_to_array_u32(key, 4);
    prng_state_t_init(obj, key);
}
    
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_xtea2_64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xtea2_64.c
 * An experimental modification of XTEA block cipher with 128-bit
 * block size and 256-bit key developed by Alex Pukall. Uses 64-bit words.
 *
 * Note:
 *
 * - 5 rounds - pass `express` battery.
 * - 7 rounds - pass `brief` and `default` batteries.
 *
 * WARNING! No cryptoanalysis of this cipher was found in literature!
 * IT MUST NOT BE USED FOR ENCRYPTION!
 *
 * References:
 *
 * 1. https://alexpukall.github.io/xtea/xtea2.txt
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xtea2_64"

typedef struct {
    uint64_t ctr[2];
    uint64_t out[2];
    uint64_t key[4];
    unsigned int pos;
} prng_state_t;

static inline uint64_t xtea2_64_mix(uint64_t v, uint64_t sum, uint64_t rkey)
{
    return (((v << 14) ^ (v >> 15)) + v) ^ (sum + rkey);
}

void prng_state_t_block(prng_state_t *obj)
{
    static const uint64_t delta = 0x9E3779B97F4A7C15;
    uint64_t a = obj->ctr[0], b = obj->ctr[1], sum = 0;
    for (int i = 0; i < 64; i++) {
        a += xtea2_64_mix(b, sum, obj->key[sum & 3]);
        sum += delta;
        b += xtea2_64_mix(a, sum, obj->key[(sum >> 23) & 3]);
    }
    obj->out[0] = a; obj->out[1] = b;
}

static uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos >= 2) {
        obj->ctr[0]++;
        prng_state_t_block(obj);
        obj->pos = 0;
    }
    return obj->out[obj->pos++];
}

void prng_state_t_init(prng_state_t *obj, const uint64_t *key)
{
    for (int i = 0; i < 4; i++) {
        obj->key[i] = key[i];
    }
    obj->ctr[0] = 0; obj->ctr[1] = 0;
    prng_state_t_block(obj);
    obj->pos = 0;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t key[4];
    for (int i = 0; i < 4; i++) {
        key[i] = 0x123456789ABCDEFull;
    }
    prng_state_t_init(obj, key);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

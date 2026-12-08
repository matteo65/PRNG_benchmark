/**
 * prng_rc4ok.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * RC4OK, a modification of classical RC4 (obsolete) PRNG. The authors
 * claim that it passes PractRand (the original RC4 doesn't pass it).
 *
 * 1. Khovayko O., Schelkunov D. RC4OK. An improvement of the RC4 stream
 *    cipher // Cryptology ePrint Archive, Paper 2023/1486.
 *    https://eprint.iacr.org/2023/1486
 * 2. https://github.com/emercoin/rc4ok/blob/main/demo_rc4ok.c
 * 3. Press W.H., Teukolsky S.A., Vetterling W.T., Flannery B.P.
 *    Numerical recipes. The Art of Scientific Computing. Third Edition.
 *    2007. Cambridge University Press. ISBN 978-0-511-33555-6.
 * 4. Sleem L., Couturier R. TestU01 and Practrand: Tools for a randomness
 *    evaluation for famous multimedia ciphers. Multimedia Tools and
 *    Applications, 2020, 79 (33-34), pp.24075-24088. ffhal-02993846f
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

#define PRNG_NAME "rc4ok"

/**
 * RC4OK PRNG state.
 */
typedef struct {
    uint8_t s[256];
    uint8_t i;
    uint32_t j;
} prng_state_t;

static inline void swap_bytes(uint8_t *a, uint8_t *b)
{
    uint8_t t = *a;
    *a = *b;
    *b = t;
}

static inline uint8_t prng_state_t_get_byte(prng_state_t *obj)
{
    uint8_t *s = obj->s, i = obj->i, j0, u;
    uint32_t j = obj->j;

    i = (uint8_t) (i + 11U);
    j = rotl32(j, 1);
    j += s[i];
    j0 = j & 0xFF;
    swap_bytes(&s[i], &s[j0]);
    u = (uint8_t) (s[i] + s[j0]);
    obj->i = i; obj->j = j;
    return s[u];    
}

static void prng_state_t_init(prng_state_t *obj, const uint8_t *key, size_t key_len)
{
    // Pre-initialize the state
    for (int i = 0, j = 0; i < 256; i++) {
        j = (j + 233) & 0xFF;
        obj->s[i] = (uint8_t) j;
    }
    // Initialize the state with the given key
    int j = 0;
    for (size_t i = 0; i < 256; i++) {
        j = (j + obj->s[i] + key[i % key_len]) & 0xFF;
        swap_bytes(&obj->s[i], &obj->s[j]);
    }
    obj->i = obj->s[j ^ 85];
    obj->j = 0;
    // Skip first 256 bytes
    for (int k = 0; k < 256; k++) {
        (void) prng_state_t_get_byte(obj);
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = 0;
    for (int i = 0; i < 4; i++) {
        uint8_t b = prng_state_t_get_byte(obj);
        x = (x << 8) | b;
    }
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t v = 0x9E3779B97F4A7C15 ^ 0x123456789ABCDEFull;
    prng_state_t_init(obj, (uint8_t *) &v, 8);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_rc4.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of RC4 CSPRNG (obsolete algorithm). 
 * This algorithm passes TestU01 BigCrush but fails practrand
 * on 1 TB of data. It also fails frequency tests for 16-bit words at
 * large samples (about 0.5 TB).
 *
 * 1. Press W.H., Teukolsky S.A., Vetterling W.T., Flannery B.P.
 *    Numerical recipes. The Art of Scientific Computing. Third Edition.
 *    2007. Cambridge University Press. ISBN 978-0-511-33555-6.
 * 2. Sleem L., Couturier R. TestU01 and Practrand: Tools for a randomness
 *    evaluation for famous multimedia ciphers. Multimedia Tools and
 *    Applications, 2020, 79 (33-34), pp.24075-24088. ffhal-02993846f
 * 3. Khovayko O., Schelkunov D. RC4OK. An improvement of the RC4 stream
 *    cipher // Cryptology ePrint Archive, Paper 2023/1486.
 *    https://eprint.iacr.org/2023/1486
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

#define PRNG_NAME "rc4"

/**
 * RC4 PRNG state.
 */
typedef struct {
    uint8_t s[256];
    uint8_t i;
    uint8_t j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t v = 0;
    uint8_t *s = obj->s, i = obj->i, j = obj->j;
    for (size_t k = 0; k < 4; k++) {
        const uint8_t ss = s[++i];
        j = (uint8_t) (j + ss);
        s[i] = s[j];
        s[j] = ss;
        const uint8_t u = (uint8_t) (s[i] + s[j]);
        v = (v << 8) | s[u];
    }
    obj->i = i; obj->j = j;
    return v;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t v = 0x9E3779B97F4A7C15U ^ 0x123456789ABCDEFull;
    for (size_t i = 0; i < 256; i++) {
        obj->s[i] = (uint8_t) i;
    }
    for (size_t i = 0, j = 0; i < 256; i++) {
        const uint8_t ss = obj->s[i];
        j = (j + ss + (v >> 56)) & 0xFF;
        obj->s[i] = obj->s[j];
        obj->s[j] = ss;
        v = (v << 56) | (v >> 8);
    }
    obj->i = 0;
    obj->j = 0;
    for (size_t k = 0; k < 32; k++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_mad0.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MaD0-ex nonlinear generator with the added linear part, modified mixer
 * and a simplified initialization procedure.
 * The next simplifications and changes were made by A.L. Voskov
 * in this implementation.
 *
 * 1. A complex initialization procedure was replaced into the generator
 *    warmup: 32 iterations for block generations are used instead of MARC-bb.
 *    Also s buffer is filled by a slightly scrambled LCG output.
 *
 * In the `ext` version:
 *
 * 1. Discrete Weyl sequence added, it provides a minimial period at least
 *    2^64. The PRNG runs correctly even if its initial state is all zeros.
 * 2. An extra rotation was added to prevent failure of the matrix rank tests.
 *    That failure was reproduced even without Weyl sequence and for the PRNG
 *    initialized by solely `get_seed64` seeder.
 *
 * References:
 *
 * 1. Jie Li, Jianliang Zheng, and Paula Whitlock. MaD0: An ultrafast nonlinear
 *    pseudorandom number generator // ACM Trans. Model. Comput. Simul. 2016.
 *    V. 26. N. 2, Article 13. https://doi.org/10.1145/2856693
 *
 * initialization procedure and added linear part was made by A.L. Voskov.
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

#define PRNG_NAME "mad0"

/**
 * MaD0 pseudorandom number generator state: a version with
 * the linear part based on the discrete Weyl sequence.
 */
typedef struct {
    uint64_t a; ///< State: register a (nonlinear part)
    uint64_t b; ///< State: register b (nonlinear part)
    uint64_t c; ///< State: register c (nonlinear part)
    uint64_t d; ///< State: register d (nonlinear part)
    uint64_t w; ///< Discrete Weyl sequence: linear part
    uint64_t s[32]; ///< State: table (nonlinear part)
    uint64_t t[64]; ///< Output buffer
    int pos; ///< Current position in the output buffer
} prng_state_t;

/**
 * Generates a block of 64 unsigned 64-bit integers.
 * An extended mixer that has an extended period and doesn't fail
 * the `matrixrank_4096_low8` statistical test.
 */
static inline void prng_state_t_ext_block(prng_state_t *obj)
{
    uint64_t ta = (obj->a += obj->c + obj->w);
    uint64_t tb = (obj->b += obj->d);
    obj->w += 0x9E3779B97F4A7C15; // Added by A.L. Voskov
    for (int i = 0; i < 32; i++) {
        obj->t[2*i] = (obj->c ^= obj->s[i] + obj->a);
        obj->c += ta ^ rotl64(tb, 17); // rotl added by A.L. Voskov
        obj->d ^= obj->c + obj->b;
        ta = rotl64(ta, 3);
        obj->d += ta ^ tb;
        obj->t[2*i + 1] = obj->s[i] = obj->d;
        tb = rotr64(tb, 5);
    }
}

static inline void prng_state_t_block(prng_state_t *obj)
{
    uint64_t ta = (obj->a += obj->c);
    uint64_t tb = (obj->b += obj->d);
    for (int i = 0; i < 32; i++) {
        obj->t[2*i] = (obj->c ^= obj->s[i] + obj->a);
        obj->c += ta ^ tb;
        obj->d ^= obj->c + obj->b;
        ta = rotl64(ta, 3);
        obj->d += ta ^ tb;
        obj->t[2*i + 1] = obj->s[i] = obj->d;
        tb = rotr64(tb, 5);
    }
}

static inline uint64_t get_bits_orig_raw(prng_state_t *obj)
{
    const uint64_t u = obj->t[obj->pos];
    if (obj->pos == 0) {
        obj->pos = 64;
        prng_state_t_block(obj);
    }
    obj->pos--;
    return u;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t u = obj->t[obj->pos];
    if (obj->pos == 0) {
        obj->pos = 64;
        prng_state_t_ext_block(obj);
    }
    obj->pos--;
    return u;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    obj->d = 0xFEDCBA987654321ull;
    obj->w = 12345678987654321;
    uint64_t lcg = obj->w;
    for (unsigned int i = 0; i < 32; i++) {
        lcg = 6906969069U * lcg + 1234567U;
        obj->s[i] = lcg ^ (lcg >> 32);
    }
    for (int i = 0; i < 8; i++) {
        obj->s[4*i]     ^= obj->a;
        obj->s[4*i + 1] ^= obj->b;
        obj->s[4*i + 2] ^= obj->c;
        obj->s[4*i + 3] ^= obj->d;
    }
    // Warmup
    for (int i = 0; i < 32; i++) {
        prng_state_t_block(obj);
    }
    obj->pos = 63;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_alfib8x5.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 4-tap additive lagged Fibonacci generator with output scrambler;
 * works only with bytes, doesn't use multiplication, may be used for 8-bit CPUs.
 * The next recurrent formula from [1] is used:
 *
 * \f[
 * x_{i} = x_{i - 61} + x_{i - 60} + x_{i - 46} + x_{i - 45} \mod 2^8
 * \f]
 *
 * The next output function is used:
 * 
 * \f[
 * u_i = 3\left(x_i \oplus (x_i \gg 5) \right) \mod 2^8
 * \f]
 *
 * XOR hides low linear complexity of the lowest bits and multiplication ---
 * linear dependencies detected by the matrix rank tests. An initial state
 * is initialized by the custom modification of XABC generator from [2].
 *
 * References:
 *
 * 1. Wu P.-C. Random number generation with primitive pentanomials //
 *    ACM Trans. Model. Comput. Simul. 2001. V. 11. N 4. P.346-351.
 *    https://doi.org/10.1145/508366.508368.
 * 2. Daniel Dunn (aka EternityForest) The XABC Random Number Generator
 *    https://eternityforest.com/doku/doku.php?id=tech:the_xabc_random_number_generator
 * 3. https://citeseerx.ist.psu.edu/document?repid=rep1&type=pdf&doi=3532b8a75efb3fe454c0d4dd68c1b09309d8288c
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

#define PRNG_NAME "alfib8x5"

enum {
    LF8X5_WARMUP = 32,
    LF8X5_BUFSIZE = 64,
    LF8X5_MASK = 0x3F
};

typedef struct {
    uint8_t x[LF8X5_BUFSIZE];
    uint8_t pos;
} prng_state_t;

static inline uint8_t get_bits8(prng_state_t *obj)
{
    uint8_t *x = obj->x;
    obj->pos++;
    uint8_t u = (uint8_t) ( x[(obj->pos - 61) & LF8X5_MASK]
        + x[(obj->pos - 60) & LF8X5_MASK]
        + x[(obj->pos - 46) & LF8X5_MASK]
        + x[(obj->pos - 45) & LF8X5_MASK] );
    x[obj->pos & LF8X5_MASK] = u;
    // Output scrambler
    // Round 1
    u = (uint8_t) (u ^ (u >> 5)); // Hide low linear complexity of lower bits
    u = (uint8_t) (u + (u << 1)); // To prevent failure of matrix rank tests
    // Round 2
    u = (uint8_t) (u ^ (u >> 6));
    u = (uint8_t) (u + (u << 3));
    return u;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = get_bits8(obj);
    }
    return out.u32;    
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{    
    uint8_t x = (uint8_t) (seed & 0xFF);
    uint8_t a = (uint8_t) ((seed >> 8) & 0xFF);
    uint8_t b = (uint8_t) ((seed >> 16) & 0xFF);
    uint8_t c = (uint8_t) ((seed >> 24) & 0xFF);
    for (int i = 0; i < LF8X5_WARMUP + LF8X5_BUFSIZE; i++) {
        x = (uint8_t) (x + 151U);
        a ^= (uint8_t) (c ^ x);
        b = (uint8_t) (b + a);
        c = (uint8_t) ((c + ((b << 7) | (b >> 1))) ^ a);
        if (i >= LF8X5_WARMUP) {
            obj->x[i - LF8X5_WARMUP] = c ^ b;
        }
    }
    obj->pos = 0;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

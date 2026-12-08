/**
 * prng_xorrot256mrt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A scrambled version of xorrot256.
 * The scrambler is bijective and based on the next nonlinear
 * transformations:
 *
 * 1. Ronald L. Rivest. On the invertibility of the XOR of rotations of
 *    a binary word https://people.csail.mit.edu/rivest/pubs/Riv11e.prepub.pdf
 * 2. Klimov, A., Shamir, A. (2003) A New Class of Invertible Mappings. In:
 *    Kaliski, B.S., Koç, ç.K., Paar, C. (eds) Cryptographic Hardware and
 *    Embedded Systems - CHES 2002. CHES 2002. Lecture Notes in Computer
 *    Science, vol 2523. Springer, Berlin, Heidelberg.
 *    https://doi.org/10.1007/3-540-36400-5_34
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

#define PRNG_NAME "xorrot256mrt"

typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t z;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x0 = obj->x, w0 = obj->w;
    uint64_t out = rotl64(6906969069U * x0, 11);
    out += (out * out | 0x40000005);
    obj->x = x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = x0 ^ w0;
    obj->w = (x0 << 3) ^ obj->z ^ rotl64(w0, 8) ^ rotl64(w0, 37);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    obj->w = 0xFEDCBA987654321ull;
    if (obj->w == 0) {
        obj->w = 0x123456789ABCDEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

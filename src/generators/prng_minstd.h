/**
 * prng_minstd.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Obsolete "minimal standard" 31-bit LCG with prime modulus.
 * It is \f$ LCG(2^{31} - 1, 16807, 0) \f$.
 *
 * @detials It is an obsolete generator that fails SmallCrush, Crush, BigCrush
 * and PractRand and its speed is comparable to SIMD version of ChaCha12 on
 * modern 64-bit x86-64 processors. This implementation of minstd includes
 * two versions:
 *
 * - `mul32` that is based on "Integer version 2" from [1]. It uses Schrage's
 *   method to be able to use only 32-bit arithmetics.
 * - `mul64` that relies on 32-bit x 32-bit multiplication that returns the
 *   upper 32 bits of 64-bit product.
 *
 * The `mul64` version is usually faster on 32-bit and 64-bit processors:
 * the required multiplication instruction is available on x86 architecture
 * since 80386.
 *
 * It is a 31-bit generator that should be tested with the `--filter=uint31`
 * key.
 *
 * Reference:
 *
 * 1. S. K. Park, K. W. Miller. Random number generators: good ones
 *    are hard to find // Communications of the ACM. 1988. V. 31. N 10.
 *    P.1192-1201. https://doi.org/10.1145/63039.63042
 * 2. https://programmingpraxis.com/2014/01/14/minimum-standard-random-number-generator/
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

#define PRNG_NAME "minstd"

typedef struct {
    uint32_t x;
} prng_state_t;

/**
 * minstd "Integer version 2" based on Schrage's method.
 */
static inline uint64_t get_bits_mul32_raw(prng_state_t *obj)
{
    static const int32_t m = 2147483647, a = 16807;
    static const int32_t q = 127773, r = 2836; // (m div a) and (m mod a)
    const int32_t x = (int32_t) obj->x;
    const int32_t hi = x / q;
    const int32_t lo = x - q * hi; // It is x mod q
    const int32_t t = a * lo - r * hi;
    obj->x = (uint32_t) ((t < 0) ? (t + m) : t);
    return obj->x << 1;
}

/**
 * minstd "Real version 1" based on 64-bit multiplication with
 * two 32-bit input arguments.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t prod = 16807ULL * obj->x;
    const uint32_t q = (uint32_t) (prod & 0x7FFFFFFFU);
    const uint32_t p = (uint32_t) (prod >> 31);
    obj->x = p + q;
    if (obj->x >= 0x7FFFFFFFU) {
        obj->x -= 0x7FFFFFFFU;
    }
    return obj->x << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = (uint32_t) (0x123456789ABCDEFull >> 33);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

/**
 * prng_kiss96.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * KISS generator: the version from DIEHARD test suite.
 * This version of KISS generator was suggested by G.Marsaglia
 * and included in his DIEHARD test suite. It is a combined generator
 * made from 32-bit LCG ("69069"), xorshift32 and some generalized
 * multiply-with-carry PRNG:
 *
 * \f[
 * z_{n} = 2z_{n-1} + z_{n-2} + c_{n-1} \mod 2^{32}
 * \f]
 *
 * The algorithm for this MWC is taken from DIEHARD FORTRAN source code
 * and uses some bithacks to implement it without 64-bit data types.
 *
 * The original FORTRAN source code:
 *
 *    do 33 jj=1,4096
 *    x=69069*x+1
 *    y=xor(y,lshift(y,13))
 *    y=xor(y,rshift(y,17))
 *    y=xor(y,lshift(y,5))
 *    k=rshift(z,2)+rshift(w,3)+rshift(carry,2)
 *    m=w+w+z+carry
 *    z=w
 *    w=m
 *    carry=rshift(k,30)
 *    33              b(jj)=x+y+w
 *
 * It seems that the original code (and its version for C) contains an
 * implementation error.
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

#define PRNG_NAME "kiss96"

typedef struct {
    uint32_t x; ///< LCG state.
    uint32_t y; ///< SHR3 state.
    uint32_t z; ///< MWC state: value.
    uint32_t w; ///< MWC state: value.
    uint32_t c; ///< MWC state: carry.
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    const uint32_t seed_lo = (uint32_t) seed;
    const uint32_t seed_hi = (uint32_t) (seed >> 32);
    obj->x = seed_lo;
    obj->y = seed_hi;
    if (obj->y == 0){
        obj->y = 0x12345678;
    }
    obj->z = (uint32_t) (seed_hi & 0xFFFF);
    obj->w = (uint32_t) (seed_hi >> 16);
    obj->c = 0;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = obj->x * 69069u + 1u;
    obj->y ^= obj->y << 13;
    obj->y ^= obj->y >> 17;
    obj->y ^= obj->y << 5;
#if SIZE_MAX <= UINT32_MAX
    const uint32_t lo = obj->w + obj->w + obj->z + obj->c;
    const uint32_t csum = ((obj->w << 1) & 0x3)
        + (obj->z & 0x3) + obj->c;
    const uint32_t hi = (obj->z >> 2) + (obj->w >> 1) + (csum >> 2);
    obj->z = obj->w;
    obj->w = lo;
    obj->c = hi >> 30;
#else
    const uint64_t m = 2U*(uint64_t)obj->w + (uint64_t)obj->z + (uint64_t)obj->c;
    obj->z = obj->w;
    obj->w = (uint32_t)m;
    obj->c = (uint32_t)(m >> 32);
#endif
    return obj->x + obj->y + obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

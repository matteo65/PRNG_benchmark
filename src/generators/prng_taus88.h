/**
 * prng_taus88.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combination of three LFSRs.
 * References:
 *
 * 1. Pierre L'Ecuyer Maximally equidistributed combined Tausworthe generators
 *    // Mathematics of Computation. 1996. V. 65. N 213. P.203-213.
 *    https://doi.org/10.1090/S0025-5718-96-00696-5
 * 2. ISO 28640:2010. Random variate generation methods (IDT)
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

#define PRNG_NAME "taus88"

typedef struct {
    uint32_t s[3];
} prng_state_t;

void prng_state_t_init(prng_state_t *obj, uint32_t s)
{
    for (int i = 0; i < 3; ) {
        if (s & 0xFFFFFFF0U) {
            obj->s[i] = s;
            i++;
        }
        s = 1664525U * s + 1U;
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

uint64_t prng_next(prng_state_t *obj)
{
    uint32_t s1 = obj->s[0], s2 = obj->s[1], s3 = obj->s[2], b;
    b  = (((s1 << 13) ^ s1) >> 19);
    s1 = (((s1 & 0xFFFFFFFEU) << 12) ^ b);
    b  = (((s2 << 2) ^ s2) >> 25);
    s2 = (((s2 & 0xFFFFFFF8U) << 4) ^ b);
    b  = (((s3 << 3 ) ^ s3) >> 11);
    s3 = (((s3 & 0xFFFFFFF0U) << 17 ) ^ b);
    obj->s[0] = s1; obj->s[1] = s2; obj->s[2] = s3;
    return (s1 ^ s2 ^ s3);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

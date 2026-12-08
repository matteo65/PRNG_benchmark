/**
 * prng_rwc32u48.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of rwc32 for 48-bit integers, useful for MS Excel,
 * LibreOffice Calc etc.
 * Its period is around 2^109, may be implemented even in the case
 * when only double precision numbers are available. 48 bit limitation is
 * due to limitations of MS Excel, it also simplified porting to 16-bit
 * platforms.
 *
 * References:
 *
 * 1. G. Marsaglia. Yet another PRNG. 01-AUG-1994.
 *    https://groups.google.com/g/sci.stat.math/c/p7aLW3TsJys
 * 2. M. Goresky, A. Klapper. Efficient multiply-with-carry random number
 *    generators with maximal period // ACM Trans. Model. Comput. Simul. 2003.
 *    V. 13. N 4. P. 310-321. https://doi.org/10.1145/945511.945514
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

#define PRNG_NAME "rwc32u48"

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t new = 29386ULL*((uint64_t)obj->y + obj->z) + obj->c;
    obj->z = obj->y;
    obj->y = obj->x;
    obj->x = (uint32_t) new;
    obj->c = (uint32_t) (new >> 32);
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->z = 0xABCDEF98;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

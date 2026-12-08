/**
 * prng_swbw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Subtract with borrow PRNG combined with "Weyl sequence"
 *
 * 1. https://doi.org/10.1103/PhysRevLett.69.3382
 * 2. https://doi.org/10.1016/0010-4655(90)90033-W
 * 3. https://doi.org/10.1214/aoap/1177005878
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

#define PRNG_NAME "swbw"

#define SWB_A 43
#define SWB_B 22

/**
 * 32-bit LCG state.
 */
typedef struct {    
    uint32_t x[SWB_A + 1];
    uint32_t c;
    uint32_t w;
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t x;
    const int64_t xj = obj->x[obj->j], xi = obj->x[obj->i];
    const int64_t t = xj - xi - (int64_t) obj->c;
    if (t >= 0) {
        x = (uint32_t) t;
        obj->c = 0;
    } else {
        x = (uint32_t) (t + 0xFFFFFFFB);
        obj->c = 1;
    }
    obj->x[obj->i] = x;
    obj->w -= 362436069;
    if (--obj->i == 0) obj->i = SWB_A;
    if (--obj->j == 0) obj->j = SWB_A;
    return x - obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x12345678;
    for (size_t i = 1; i <= SWB_A; i++) {
        obj->x[i] = 0x87654321;
    }    
    obj->c = 1;
    obj->x[1] |= 1;
    obj->x[2] = (obj->x[2] >> 1) << 1;
    obj->i = SWB_A; obj->j = SWB_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

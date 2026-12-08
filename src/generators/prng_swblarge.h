/**
 * prng_swblarge.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Subtract with borrow PRNG.
 *
 * 1. https://doi.org/10.18637/jss.v007.i03
 * 2. https://doi.org/10.1103/PhysRevLett.69.3382
 * 3. https://doi.org/10.1016/0010-4655(90)90033-W
 * 4. https://doi.org/10.1214/aoap/1177005878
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

#define PRNG_NAME "swblarge"

#define SWB_A 920
#define SWB_B 856

/**
 * 32-bit SWB state.
 */
typedef struct {    
    uint32_t x[SWB_A + 1];
    uint32_t c;
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const int64_t b = 1ll << 32;
    uint32_t x;
    const int64_t xj = obj->x[obj->j], xi = obj->x[obj->i];
    const int64_t t = xj - xi - (int64_t) obj->c;
    if (t >= 0) {
        x = (uint32_t) t;
        obj->c = 0;
    } else {
        x = (uint32_t) (t + b);
        obj->c = 1;
    }
    obj->x[obj->i] = x;
    if (--obj->i == 0) obj->i = SWB_A;
    if (--obj->j == 0) obj->j = SWB_A;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t i = 0; i <= SWB_A; i++) {
    state += i;
        obj->x[i] = (uint32_t) pcg_bits64(&state);
    }
    // Ensure state validity
    obj->c = 1;
    obj->x[1] |= 1;
    obj->x[2] = (obj->x[2] >> 1) << 1;
    obj->i = SWB_A; obj->j = SWB_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

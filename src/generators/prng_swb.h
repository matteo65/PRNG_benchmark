/**
 * prng_swb.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Subtract with borrow PRNG with prime modulus.
 * Fails birthday spacings test and gap test. Also causes biases
 * in Wolff algorithm for 2D Ising model by Monte-Carlo method, see the
 * `ising16_wolff` test in the `ising` battery. It means that SWB generators
 * mustn't be used as a general purpose PRNGs. Their quality may be improved
 * by the decimation/luxury level but it makes them 10 and more times slower
 * than modern CSPRNGs.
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

#define PRNG_NAME "swb"

#define SWB_A 43
#define SWB_B 22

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
    uint32_t t = obj->x[obj->j] - obj->x[obj->i] - obj->c;
    if (obj->x[obj->j] < t) {
        t -= 5; // The base is 2^{32} - 5
        obj->c = 1;
    } else {
        obj->c = 0;
    }
    obj->x[obj->i] = t;
    if (--obj->i == 0) { obj->i = SWB_A; }
    if (--obj->j == 0) { obj->j = SWB_A; }
    return t;
}

static inline void prng_seed(prng_state_t *obj)
{
    for (size_t i = 1; i <= SWB_A; i++) {
        obj->x[i] = 0x12345678;
        if (obj->x[i] >= 0xFFFFFFFB) {
            obj->x[i] = 0xFFFFFFFA;
        }
    }
    obj->c = 1;
    obj->x[1] = (obj->x[1] >> 1) << 1;
    obj->i = SWB_A; obj->j = SWB_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

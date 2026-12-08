/**
 * prng_swbmwc32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combined 32-bit generator made from subtract-with-borrow (SWB) and
 * multiply-with-carry PRNG.
 * Taken from DIEHARD test suite. It fails the `gap_inv8` test from
 * `brief`, `default` and `full` batteries that makes it unsuitable as a general
 * purpose pseudorandom number generator.
 *
 * 1. George Marsaglia, Arif Zaman. A New Class of Random Number Generators //
 *    Ann. Appl. Probab. 1991. V. 1. N.3. P. 462-480
 *    https://doi.org/10.1214/aoap/1177005878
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

#define PRNG_NAME "swbmwc32"

#define SWB_A 37
#define SWB_B 24

/**
 * 32-bit SWBMWC state.
 */
typedef struct {    
    uint32_t x[SWB_A];
    uint32_t c;
    uint32_t mwc;
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t MWC_A = 30903;
    // SWB part
    const uint32_t xj = obj->x[obj->j], xi = obj->x[obj->i];
    const uint32_t t = xj - xi - obj->c;
    obj->c = (xj < t) ? 1 : 0;
    obj->x[obj->i] = t;
    if (obj->i == 0) { obj->i = SWB_A; }
    if (obj->j == 0) { obj->j = SWB_A; }
    obj->i--;
    obj->j--;
    // MWC part
    obj->mwc = (obj->mwc & 0xFFFFu) * MWC_A + (obj->mwc >> 16);
    return t + obj->mwc;
}

static inline void prng_seed(prng_state_t *obj)
{
    for (size_t i = 0; i < SWB_A; i++) {
        obj->x[i] = (uint32_t) 0x123456789ABCDEFull;
    }
    obj->c = 1;
    obj->x[1] |= 1;
    obj->x[2] = (obj->x[2] >> 1) << 1;
    obj->mwc = (uint32_t) (0x987654321FEDCBAull & 0xFFFFFFF) | 0x1;
    obj->i = SWB_A - 1; obj->j = SWB_B - 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

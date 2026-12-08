/**
 * prng_mwc64_2p58.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit multiply-with-carry PRNG taken from KISS64 generator
 * by George Marsaglia.
 * It is developed by George Marsaglia, uses \f$ b = 2^64 \f$,
 * \f$a = 2^{58} + 1\f$, its period is around \f 2^{121.00} \f$.
 *
 * References:
 *
 * - https://groups.google.com/g/comp.lang.fortran/c/qFv18ql_WlU
 * - https://www.thecodingforums.com/threads/64-bit-kiss-rngs.673657/
 * - https://ssau.ru/pagefiles/sbornik_pit_2021.pdf
 *
 * KISSS64 algorithm was developed by George Marsaglia.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "mwc64_2p58"

typedef struct {
    uint64_t x;  ///< MWC state 1
    uint64_t c;  ///< MWC state 2
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t t = (obj->x << 58) + obj->c;
    obj->c = obj->x >> 6;
    obj->x += t;
    obj->c += (obj->x < t);
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    do {obj->x = 0x123456789ABCDEFull; } while (obj->x == 0);    
    obj->c = 0x987654321FEDCBAull >> 16;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

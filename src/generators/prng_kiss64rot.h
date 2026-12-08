/**
 * prng_kiss64rot.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit modification of KISS pseudorandom number generator
 * made by A.L. Voskov. Its period is shorted than in the original
 * KISS64 but performance is slightly higher.
 *
 * References to the original KISS64 by G. Marsaglia:
 *
 * - https://groups.google.com/g/comp.lang.fortran/c/qFv18ql_WlU
 * - https://www.thecodingforums.com/threads/64-bit-kiss-rngs.673657/
 * - https://ssau.ru/pagefiles/sbornik_pit_2021.pdf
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

#define PRNG_NAME "kiss64rot"

/**
 * KISS64-rot PRNG state.
 * Contains states of 3 PRNG: LCG, XSH, MWC.
 * z, w and jsr musn't be initialized with zeros.
 */
typedef struct {
    uint64_t mwc;  ///< MWC state
    uint64_t xr;   ///< XSH state
    uint64_t lcg;  ///< LCG state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // MWC generator
    const uint64_t u = rotl64(obj->lcg, 5) + obj->xr + obj->mwc;
    // MWC generator
    obj->mwc = 0xff676488U * (obj->mwc & 0xFFFFFFFF) + (obj->mwc >> 32);
    // XSH generator
    obj->xr ^= obj->xr << 5;
    obj->xr ^= rotl64(obj->xr, 13) ^ rotl64(obj->xr, 47);
    // LCG generator
    obj->lcg = 6906969069ULL * obj->lcg + 1234567ULL;
    return u;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->mwc = (0x123456789ABCDEFull & 0x7fffffffffffffffU) | 1;
    obj->xr = 0x987654321FEDCBAull;
    if (obj->xr == 0) {
        obj->xr = 0xCAFEBABEDEADBEEFU;
    }
    obj->lcg = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

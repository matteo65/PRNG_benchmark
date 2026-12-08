/**
 * prng_kiss32rot.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 32-bit modification of KISS pseudorandom number generator
 * made by A.L. Voskov. Its period is shorted than in the original
 * KISS64 but performance is slightly higher.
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

#define PRNG_NAME "kiss32rot"

/**
 * KISS64-rot PRNG state.
 * Contains states of 3 PRNG: LCG, XSH, MWC.
 * z, w and jsr musn't be initialized with zeros.
 */
typedef struct {
    uint32_t mwc;  ///< MWC state
    uint32_t xr;   ///< XSH state
    uint32_t lcg;  ///< LCG state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // MWC generator
    const uint32_t u = rotl32(obj->lcg, 3) + obj->xr + obj->mwc;
    // MWC generator
    obj->mwc = 63885U * (obj->mwc & 0xFFFF) + (obj->mwc >> 16);
    // XSH generator
    obj->xr ^= obj->xr << 1;
    obj->xr ^= rotl32(obj->xr, 9) ^ rotl32(obj->xr, 27);
    // LCG generator
    obj->lcg = 69069U * obj->lcg + 12345U;
    return u;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->mwc = (0x12345678 & 0x7fffffffU) | 1;
    obj->xr = 0x87654321;
    if (obj->xr == 0) {
        obj->xr = 0xDEADBEEFU;
    }
    obj->lcg = 0xABCDEF98;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

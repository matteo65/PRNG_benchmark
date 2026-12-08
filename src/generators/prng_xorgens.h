/**
 * prng_xorgens.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit version of xor4096i ("xorgens") generator by R.P. Brent.
 * This PRNG is based on xorgens 3.06 library by R.P. Brent.
 * The code was simplified by exclusion of 32-bit architectures support.
 * It was also made reentrant.
 *
 * References:
 *
 * - https://maths-people.anu.edu.au/~brent/random.html
 * - Brent R.P. Some long-period random number generators using shifts and xors
 *   // ANZIAM J. 2007. V.48. P. C188--C202. https://doi.org/10.21914/anziamj.v48i0.40
 *   Proceedings of the 13th Biennial Computational Techniques and Applications
 *   Conference, CTAC-2006. Editors: Wayne Read  and A. J. Roberts
 *
 * environment by A.L. Voskov.
 *
 * Copyright (C) 2004, 2006, 2008, 2017 R. P. Brent.
 *
 * Copyright (C) 2025-2026 A.L. Voskov.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License,
 * version 2, June 1991, as published by the Free Software Foundation.
 * For details see http://www.gnu.org/copyleft/gpl.html .
 *
 * If you would like to use this software but the GNU GPL creates legal
 * problems, then please contact the author to negotiate a special
 * agreement.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xorgens"

enum {
    wlen = 64,
    r    = 64,
    s    = 53,
    a    = 33,
    b    = 26,
    c    = 27,
    d    = 29,
    ws   = 27 
};

typedef struct {
    uint64_t w;
    uint64_t weyl;
    uint64_t x[r];
    int i;
} prng_state_t;

static inline uint64_t xor4096i_lfsr(prng_state_t *obj)
{
    uint64_t t, v;
    obj->i = (obj->i + 1) & (r - 1);          // Assumes that r is a power of two
    t = obj->x[obj->i];                       
    v = obj->x[(obj->i + (r - s)) & (r - 1)]; // Index is (i-s) mod r
    t ^= t << a;  t ^= t >> b;                // (I + L^a)(I + R^b)
    v ^= v << c;  v ^= v >> d;                // (I + L^c)(I + R^d)
    obj->x[obj->i] = (v ^= t);                // Update circular array
    return obj->x[obj->i];
}

static inline uint64_t xor4096i(prng_state_t *obj)
{
    uint64_t xs = xor4096i_lfsr(obj);         // Update LFSR
    obj->w += obj->weyl;                      // Update Weyl generator
    return (xs + (obj->w ^ (obj->w >> ws)));  // Return combination
}

void xor4096i_init(prng_state_t *obj, uint64_t seed)
{
    uint64_t v;
    unsigned int k;
    obj->i = -1;
    // weyl = odd approximation to 2**wlen * (3-sqrt(5))/2.
    obj->weyl = 0x61c8864680b583eb;                 
    v = (seed != 0) ? seed : ~seed;  // v must be nonzero

    for (k = wlen; k > 0; k--) {     // Avoid correlations for close seeds
        v ^= v << 10; v ^= v >> 15;  // Recurrence has period 2**wlen-1 
        v ^= v << 4;  v ^= v >> 13;  // for wlen = 32 or 64
    }
    for (obj->w = v, k = 0; k < r; k++) { // Initialise circular array
        v ^= v << 10; v ^= v >> 15; 
        v ^= v << 4;  v ^= v >> 13;
        obj->x[k] = v + (obj->w += obj->weyl);                
    }
    for (obj->i = r - 1, k = 4 * r; k > 0; k--) { // Discard first 4*r results
        (void) xor4096i_lfsr(obj);
    }
}

uint64_t prng_next(prng_state_t *obj)
{
    return xor4096i(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    // 0xEE552A03E4F2D9FA --strange linearcomp seed
    xor4096i_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

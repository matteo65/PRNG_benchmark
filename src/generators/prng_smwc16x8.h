/**
 * prng_smwc16x8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple multiply-with carry generator for 16-bit systems.
 * May be useful for retrocomputing. Passes the `express`, `brief`,
 * `default`, `full` batteries. Uses a simple output scrambler to hide
 * possible artefacts (inspired by MWC256XXA3, tuned for a very bad
 * multiplier).
 *
 * PractRand 0.94: >= 1 TiB
 *
 * Uses the next recurrent formula for updatings its internal state:
 *
 * \f[
 * x_{i} = a x_{i - 8} + c_{i - 1} \mod 2^{16}
 * \f]
 *
 * \f[
 * c_{i} = \lfloor \frac{a x_{i - 8} + c_{i - 1}}{\mod 2^{16}} \rfloor
 * \f]
 *
 * Uses the next output scrambler:
 *
 * \f[
 * u_{i} = \left(x_i \oplus (x_{i-1} \lll 3) \right) + (x_{i-1} \lll 9) \mod 2^{16}
 * \f]
 * 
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

#define PRNG_NAME "smwc16x8"

typedef struct {
    uint16_t x[8];
    uint16_t c;
    uint8_t pos;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    static const uint32_t a = 59814;
    //static const uint32_t a = 1569;
    static const uint32_t a_lcg = 62517;
    uint16_t x_prev = obj->x[obj->pos++];
    obj->pos &= 0x7;
    uint32_t p = a * (uint32_t) (obj->x[obj->pos]) + obj->c;
    uint16_t x = (uint16_t) p;
    obj->x[obj->pos] = x;
    obj->c = (uint16_t) (p >> 16);
    // Scrambler: tested with the 1569 bad multiplier (1 TiB with "unusual" in BCFN)
    return (uint16_t) ( (a_lcg * x) ^ rotl16(x_prev, 7) );
//  Possible alternative scrambler and bad multiplier: 123
//    return (x ^ rotl16(x_prev, 3)) + rotl16(x_prev, 9);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint32_t hi = get_bits16(obj);
    uint32_t lo = get_bits16(obj);
    return (hi << 16) | lo;
}

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->c = 1;
    for (unsigned int i = 0; i < 8; i++) {
        const unsigned int sh = (i % 4) * 16;
        obj->x[i] = (uint16_t) ((seed >> sh) + i);
    }
    obj->pos = 0;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

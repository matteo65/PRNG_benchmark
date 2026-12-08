/**
 * prng_arxfw16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW-16 experimental chaotic generator.
 * It was made as a toy generator to make a scaled down version of
 * arxfw64 PRNG suitable for 16-bit processors such as Intel 8086.
 * The "FW" means "Feystel-Weyl"
 *
 * WARNING! The minimal guaranteed period is only 2^16, the average period is
 * small is only about 2^47, bad seeds are theoretically possible. Usage of
 * this generator for statistical, scientific and engineering computations is
 * strongly discouraged!
 *
 * Versions with `++` and `Weyl` behave reasonably well in empirical testing:
 *
 * - TestU01: BigCrush
 * - PractRand 0.94: fail at 16 TiB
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

#define PRNG_NAME "arxfw16"

/**
 * arxfw16 PRNG state.
 */
typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t w;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    static const uint16_t inc = 0x9E37;
    uint16_t a = obj->a, b = obj->b;
    b = (uint16_t) (b + obj->w);    
    a = (uint16_t) (a + (rotl16(b, 3)  ^ rotl16(b, 8) ^ b));
    b = (uint16_t) (b ^ (rotl16(a, 15) + rotl16(a, 8) + a));
    obj->a = b;
    obj->b = a;
    obj->w = (uint16_t) (obj->w + inc);
    return obj->a ^ obj->b;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = get_bits16(obj);
    const uint32_t b = get_bits16(obj);
    return a | (b << 16);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->a = (uint16_t) seed;
    obj->b = (uint16_t) (seed >> 16);
    obj->w = (uint16_t) (seed >> 32);
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

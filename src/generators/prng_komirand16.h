/**
 * prng_komirand16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Komirand16 is a 16-bit modification of nonlinear chaotic pseudorandom
 * number generator suggested by Aleksey Vaneev. The algorithm description and
 * official test vectors can be found at https://github.com/avaneev/komihash
 *
 * This modification is a "toy generator" made only for demonstration and
 * research. It fails a lot of tests!
 *
 * The 16-bit version for testing:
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

#define PRNG_NAME "komirand16"

/**
 * Komirand16 PRNG state.
 */
typedef struct {
    uint16_t st1;
    uint16_t st2;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    static const uint16_t inc = 0xaaaa;
    uint16_t s1 = obj->st1, s2 = obj->st2;
    const uint32_t mul = (uint32_t) s1 * (uint32_t) s2;
    const uint16_t mul_lo = (uint16_t) (mul & 0xFFFF);
    const uint16_t mul_hi = (uint16_t) (mul >> 16);
    s2 = (uint16_t) (s2 + mul_hi + inc);
    s1 = (uint16_t) (mul_lo ^ s2);
    obj->st1 = s1;
    obj->st2 = s2;
    return s1;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = get_bits16(obj);
    const uint32_t b = get_bits16(obj);
    return a | (b << 16);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint32_t seed = 0x12345678;
    obj->st1 = (uint16_t) seed;
    obj->st2 = obj->st1;
    //intf->printf("%X %X\n", (unsigned int) obj->st1, (unsigned int) obj->st2);
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

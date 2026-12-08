/**
 * prng_kiss64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit version of KISS pseudorandom number generator
 * by George Marsaglia. It has period about 2^123.
 * It is developed by George Marsaglia. References:
 *
 * - https://groups.google.com/g/comp.lang.fortran/c/qFv18ql_WlU
 * - https://www.thecodingforums.com/threads/64-bit-kiss-rngs.673657/
 * - https://ssau.ru/pagefiles/sbornik_pit_2021.pdf
 *
 * It uses the 128-bit MWC generator with the next prime modulus:
 *
 * \f[
 * m = (2^{58} + 1)\cdot 2^{64} - 1
 * \f]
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

#define PRNG_NAME "kiss64"

/**
 * KISS64 PRNG state.
 * Contains states of 3 PRNG: LCG, XSH, MWC.
 * z, w and jsr musn't be initialized with zeros.
 */
typedef struct {
    uint64_t x;  ///< MWC state 1
    uint64_t c;  ///< MWC state 2
    uint64_t y;  ///< XSH state
    uint64_t z;  ///< LCG state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // MWC generator
    uint64_t t = (obj->x << 58) + obj->c;
    obj->c = obj->x >> 6;
    obj->x += t;
    obj->c += (obj->x < t);
    // XSH generator
    uint64_t y = obj->y;
    y ^= (y << 13);
    y ^= (y >> 17);
    y ^= (y << 43);
    obj->y = y;
    // LCG generator
    obj->z = 6906969069LL * obj->z + 1234567;
    // Output (combination of generators)
    return (obj->x + obj->y + obj->z);
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t mask58 = 0x3FFFFFFFFFFFFFFULL;
    do { obj->x = 0x123456789ABCDEFull; } while (obj->x == 0);
    do { obj->c = 0x987654321FEDCBAull & mask58; } while (obj->c == 0);
    do { obj->y = 0xABCDEF123456789ull; } while (obj->y == 0);
    obj->z = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

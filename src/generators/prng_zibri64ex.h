/**
 * prng_zibri64ex.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Zibri64ex is a modification of Zibri128 chaotic generator
 * made by A.L. Voskov.
 * It still fails the hamming_distr test at large samples:
 *
 *    ----- Test 1 of 1 (hamming_distr)
 *    Hamming weights distribution test (histogram)
 *      Sample size, values:     137438953472 (2^37.00 or 10^11.14)
 *      Blocks analysis results
 *            bits |        z          p |    z_xor      p_xor
 *              32 |    0.328      0.371 |   -0.409      0.659
 *              64 |   -1.789      0.963 |    0.434      0.332
 *             128 |    6.804   5.08e-12 |   18.883   7.83e-80
 *             256 |    2.264     0.0118 |    7.626   1.21e-14
 *             512 |   -0.318      0.625 |    3.519   0.000217
 *            1024 |    0.143      0.443 |    4.195   1.36e-05
 *            2048 |    1.303     0.0963 |   -0.067      0.527
 *            4096 |    0.557      0.289 |    0.393      0.347
 *            8192 |    0.811      0.209 |    0.669      0.252
 *           16384 |   -0.626      0.734 |   -0.111      0.544
 *      Final: z =  18.883, p = 7.83e-80
 *
 *    ==================== 'CUSTOM' battery report ====================
 *    Generator name:    Zibri64ex
 *    Output size, bits: 32
 *    Used seed:         _01_+LPlFg5XKqOUyGMd8XHJv6LRbiaRu7rzM/47Y3uqXhI=
 *
 *        # Test name                    xemp              p Interpretation 
 *    ----------------------------------------------------------------------
 *        1 hamming_distr             18.8833       7.83e-80 FAIL           
 *    ----------------------------------------------------------------------
 *    Elapsed time:  00:17:26
 *    Used seed:     _01_+LPlFg5XKqOUyGMd8XHJv6LRbiaRu7rzM/47Y3uqXhI=
 *
 * References:
 *
 * 1. https://github.com/lemire/testingRNG/issues/17
 * 2. https://github.com/Zibri
 * 3. http://www.zibri.org/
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

#define PRNG_NAME "zibri64ex"

typedef struct {
    uint32_t s[2]; ///< Nonlinear part, "mixer".
    uint32_t ctr;  ///< Linear part, "discrete Weyl sequence'.
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t s0 = obj->s[0], s1 = obj->s[1];
    obj->s[0] = rotl32(s0 + s1, 27);
    obj->s[1] = rotl32(s0, 11) + (obj->ctr += 0x9E3779B9);
    return s0 ^ s1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x12345678;
    obj->s[1] = 0x87654321;
    obj->ctr  = 0xABCDEF98;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

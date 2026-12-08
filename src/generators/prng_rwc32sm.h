/**
 * prng_rwc32sm.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * @brief
 * Its period is around 2^93; the RWC generator is a specialized form
 * of LCG (linear congruential generator) with prime modulus. It is based
 * on the next recurrent formula:
 *
 * \f[
 * u_i = a_1 x_{i-1} + a_2 x_{i-2} + c_{i-1}
 * \f]
 *
 * \f[
 * c_i = \left\lfloor \dfrac{u_i}{b} \right\rfloor;~
 * x_i = u_i \mod b
 * \f]
 *
 * It corresponds to the next multplicative congruential generator:
 *
 * \f[
 * \begin{array}{l}
 * m=a_2b^2 + a_1b - 1\\
 * a_\mathrm{MCG} = b^{-1} \mod m\\
 * x_\mathrm{MCG} = b^2 c + x_{-2} + b\left(x_{-1} - a_1 x_{-2}\right) \\
 * \end{array}
 * \f]
 *
 * References:
 *
 * 1. G. Marsaglia. Yet another PRNG. 01-AUG-1994.
 *    https://groups.google.com/g/sci.stat.math/c/p7aLW3TsJys
 * 2. M. Goresky, A. Klapper. Efficient multiply-with-carry random number
 *    generators with maximal period // ACM Trans. Model. Comput. Simul. 2003.
 *    V. 13. N 4. P. 310-321. https://doi.org/10.1145/945511.945514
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

#define PRNG_NAME "rwc32sm"

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t new = 1111111464ULL*((uint64_t)obj->x + obj->y) + obj->c;
    obj->y = obj->x;
    obj->x = (uint32_t) new;
    obj->c = (uint32_t) (new >> 32);
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

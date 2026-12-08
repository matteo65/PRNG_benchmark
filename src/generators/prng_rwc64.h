/**
 * prng_rwc64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * @brief
 * Its period is around 2^244; the RWC generator is a specialized form
 * of LCG (linear congruential generator) with prime modulus. It is based
 * on the next recurrent formula:
 *
 * \f[
 * u_i = a_2 x_{i-2} + a_3 x_{i-3} + c_{i-1}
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
 * m=a_3 b^3 + a_2 b^2 - 1\\
 * a_\mathrm{MCG} = b^{-1} \mod m\\
 * x_\mathrm{MCG} = b^3 c + b^2\left(x_{-1} - a_2 x_{-3}\right) x_{-2} + bx_{-2} + x_{-3} \\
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

#define PRNG_NAME "rwc64"

/**
 * RWC64 pseudorandom number generator state.
 */
typedef struct {
    uint64_t x; ///< x_(n-1)
    uint64_t y; ///< x_(n-2)
    uint64_t z; ///< x_(n-3)
    uint64_t c; ///< carry
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 12345671234567586U;
    uint64_t new_hi = 0, new_lo = obj->y;
    unsigned_add128(&new_hi, &new_lo, obj->z);
    umuladd_128x128p64w(0, a, &new_hi, &new_lo, obj->c);
    obj->z = obj->y;
    obj->y = obj->x;
    obj->x = new_lo;
    obj->c = new_hi;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

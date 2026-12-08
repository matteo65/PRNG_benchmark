/**
 * prng_mall32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * "Mother-of-all" 32-bit PRNG by G. Marsaglia from DIEHARD CD-ROM.
 * It is a MWC/RWC (multiply-with-carry/recursion-with-carry)
 * generator: a MCG (multiplicative congruential generator) with a specific
 * for of prime modulus that allows an efficient implementation. Its period
 * is around 2^158. It is also theoretically possible to make a jump function.
 *
 * See Eq.6 in the article by Goresky and Klapper to map it to the LCG.
 *
 * References:
 *
 * 1. https://web.archive.org/web/20160125103112/http://stat.fsu.edu/pub/diehard/
 * 2. https://web.archive.org/web/20070402163410/http://www.cs.hku.hk/%7Ediehard/cdrom/
 * 3. https://pbcrypto.basicaware.de/ShowAlgorithm.aspx?id=45
 * 4. G. Marsaglia. Yet another PRNG. 01-AUG-1994.
 *    https://groups.google.com/g/sci.stat.math/c/p7aLW3TsJys
 * 5. M. Goresky, A. Klapper. Efficient multiply-with-carry random number
 *    generators with maximal period // ACM Trans. Model. Comput. Simul. 2003.
 *    V. 13. N 4. P. 310-321. https://doi.org/10.1145/945511.945514
 *
 * Python 3.x script for parameters check:
 *
 *    import sympy, math
 *    b = 2**32
 *    m = 2111111111*b**4 + 1492*b**3 + 1776*b**2 + 5115*b - 1
 *    print(sympy.isprime(m), sympy.isprime((m-1)//2))
 *    period = sympy.n_order(b, m)
 *    print(period, math.log2(period))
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

#define PRNG_NAME "mall32"

/**
 * Mother-of-all PRNG (32-bit version from DIEHARD CD-ROM) state.
 */
typedef struct {
    uint32_t x[4]; ///< (x(n-4), x(n-3), x(n-2), x(n-1)
    uint32_t c;    ///< carry
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t prod = 2111111111U * (uint64_t)obj->x[0] + // x(n-4)
        1492U * (uint64_t)obj->x[1] + // x(n-3)
        1776U * (uint64_t)obj->x[2] + // x(n-2)
        5115U * (uint64_t)obj->x[3] + (uint64_t)obj->c; // x(n-1), c
    obj->x[0] = obj->x[1];
    obj->x[1] = obj->x[2];
    obj->x[2] = obj->x[3];
    obj->x[3] = (uint32_t) prod;
    obj->c = (uint32_t) (prod >> 32);
    return obj->x[3];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->c = 12345U;
    seeds_to_array_u32(obj->x, 4);    
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

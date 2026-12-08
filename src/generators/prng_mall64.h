/**
 * prng_mall64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * "Mother-of-all" 64-bit PRNG made by A.L. Voskov is a modification
 * of the similar 32-bit PRNG by G. Marsaglia from DIEHARD CD-ROM.
 * It is a MWC/RWC (multiply-with-carry/recursion-with-carry)
 * generator: a MCG (multiplicative congruential generator) with a specific
 * for of prime modulus that allows an efficient implementation. Its period
 * is around 2^319. It is also theoretically possible to make a jump function.
 *
 * See Eq.6 in the article by Goresky and Klapper to map it to the LCG.
 *
 * It is a fairly slow generator (around 1-1.5 cpb) and is interesting more
 * as an experiment.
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
 *    b = 2**64
 *    m = 18000_69069_69069_69069*b**4 + 69069_69069*b**3 + \
 *        1147_1147*b**2 + 90050_90050*b - 1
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

#define PRNG_NAME "mall64"

/**
 * 64-bit adaptation of Mother-of-all PRNG (based on its 32-bit
 * version from DIEHARD CD-ROM) state.
 */
typedef struct {
    uint64_t x[4]; ///< (x(n-4), x(n-3), x(n-2), x(n-1)
    uint64_t c;    ///< carry
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t sum_hi, sum_lo, prod_hi, prod_lo;
    sum_lo  = unsigned_mul128(18000690696906969069U, obj->x[0], &sum_hi);  // x(n-4)
    unsigned_add128(&sum_hi, &sum_lo, obj->c);                             // carry
    prod_lo = unsigned_mul128(6906969069U,           obj->x[1], &prod_hi); // x(n-3)
    unsigned_add128(&sum_hi, &sum_lo, prod_lo); sum_hi += prod_hi;
    prod_lo = unsigned_mul128(11471147U,             obj->x[2], &prod_hi); // x(n-2)
    unsigned_add128(&sum_hi, &sum_lo, prod_lo); sum_hi += prod_hi;
    prod_lo = unsigned_mul128(9005090050U,           obj->x[3], &prod_hi); // x(n-1)
    unsigned_add128(&sum_hi, &sum_lo, prod_lo); sum_hi += prod_hi;    
    obj->x[0] = obj->x[1];
    obj->x[1] = obj->x[2];
    obj->x[2] = obj->x[3];
    obj->x[3] = sum_lo;
    obj->c = sum_hi;
    return sum_lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->c = 1234567890U;
    seeds_to_array_u64(obj->x, 4);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

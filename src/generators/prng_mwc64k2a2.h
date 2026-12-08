/**
 * prng_mwc64k2a2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mwc64k2a2 is a modification of MWC (multiply-with-carry) generator
 * with two taps and large period.
 * Designed for 64-bit computers, resembles Mother-Of-All PRNG from
 * DIEHARD CD-ROM. Developed by P. L'Ecuyer. Passes at least 16 TiB in
 * PractRand 0.96.
 *
 * It uses the next recurrent formula:
 *
 * \f[
 * p = a_1 x_{n-1} + a_2 x_{n-2} + c_{n-1};~
 * x_n = p \mod b;~
 * c_n = \left\lfloor \frac{p}{b} \right\rfloor
 * \f]
 * `a1 = 0x2ae390b92740f6d`, `a2 = 0x6fcce264fcc37`, `b = 2**64`.
 *
 * The generator is equivaled to multiplicative congruential generator with
 * prime modulus and \f$ b^{-1} \mod m \f$ multiplier. The modulus value is
 * \f$ a_2 b^2 + a_1 b - 1\f$. The period is \f$(m - 1) / 2 = 2^{177.80}\f$.
 *
 * \f[
 * m - 1 = 2 \times 79 \times 1621 \times 11411 \times 229001607311628305290681164517733587836296671
 * \f]
 *
 * References:
 *
 * 1. https://github.com/pierrelecuyer/LatMRG/blob/master/examples/TestMWCSpeed.cc
 * 2. https://web.archive.org/web/20160125103112/http://stat.fsu.edu/pub/diehard/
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

#define PRNG_NAME "mwc64k2a2"

typedef struct {
    uint64_t x0; ///< x_{-1}
    uint64_t x1; ///< x_{-2}
    uint64_t c;  ///< carry
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t out = obj->x0;
    uint64_t sum_hi, sum_lo, prod_hi, prod_lo;
    sum_lo  = unsigned_muladd128(0x2ae390b92740f6d, obj->x0, obj->c, &sum_hi); // ax(n-1) + c
    prod_lo = unsigned_mul128(0x6fcce264fcc37, obj->x1, &prod_hi);   // x(n-2)
    unsigned_add128(&sum_hi, &sum_lo, prod_lo); sum_hi += prod_hi;
    obj->x1 = obj->x0;
    obj->x0 = sum_lo;
    obj->c = sum_hi;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x0 = 0x123456789ABCDEFull;
    obj->x1 = 0x987654321FEDCBAull;
    obj->c = 0x12345678;
}


#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

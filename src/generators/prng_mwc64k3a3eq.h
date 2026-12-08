/**
 * prng_mwc64k3a3eq.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mwc64k3a3eq is a modification of MWC (multiply-with-carry) generator
 * with three taps and large period.
 * Designed for 64-bit computers, resembles Mother-Of-All PRNG from
 * DIEHARD CD-ROM. Developed by P. L'Ecuyer. Passes at least 16 TiB in
 * PractRand 0.96.
 *
 * It uses the next recurrent formula (\f$ a=\mathrm{1D495210185C}_{16}\f$):
 *
 * \f[
 * p = a \cdot (x_{n-1} + x_{n-2} + x_{n-3}) + c_{n-1};~
 * x_n = p \mod b;~
 * c_n = \left\lfloor \frac{p}{b} \right\rfloor
 * \f]
 *
 * The generator is equivaled to multiplicative congruential generator with
 * prime modulus and \f$ b^{-1} \mod m \f$ multiplier. The modulus value is
 * \f$ a(b^3 + b^2 + b^1) - 1\f$. The period is \f$(m - 1) / 2 = 2^{235.87}\f$.
 *
 * \f[
 * m - 1 = 2 \times 59 \times 280870353198976367 \times 6113234373790461327037 \times 997622314422762183552453202943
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

#define PRNG_NAME "mwc64k3a3eq"

typedef struct {
    uint64_t x[3];
    uint64_t c;
} prng_state_t;

// prod = 
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 0x1d495210185c, x0 = obj->x[0];
    uint64_t sum_hi = 0, sum_lo = obj->x[0], tmp;
    unsigned_add128(&sum_hi, &sum_lo, obj->x[1]);
    unsigned_add128(&sum_hi, &sum_lo, obj->x[2]);
    sum_lo = unsigned_muladd128(a, sum_lo, obj->c, &tmp);
    sum_hi = a * sum_hi + tmp;
    obj->x[2] = obj->x[1];
    obj->x[1] = obj->x[0];
    obj->x[0] = sum_lo;
    obj->c = sum_hi;
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x[0] = 0x123456789ABCDEFull;
    obj->x[1] = 0x987654321FEDCBAull;
    obj->x[2] = 0xABCDEF123456789ull;
    obj->c = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

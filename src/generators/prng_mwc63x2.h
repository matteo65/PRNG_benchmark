/**
 * prng_mwc63x2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Mwc63x2 combined PRNG: consists of two MWC (multiply-with-carry)
 * generators.
 * It is a combination of two MWC (Multiply-With-Carry) generators
 * designed to the signed 64-bit integers typical for Java or Oberon dialects.
 * This generator doesn't use integer overflows. The algorithm is fairly
 * robust and passes the next tests:
 *
 * With intentionally bad multipliers (4005 and 3939):
 *
 * - Passes `express`, `brief`, `default`, `full`.
 * - Passes SmallCrush, Crush, BigCrush from TestU01.
 * - PractRand: >= 2 TiB.
 *
 * With good multipliers:
 *
 * - Passes `express`, `brief`, `default`, `full`.
 * - Passes SmallCrush, Crush, BigCrush from TestU01.
 * - PractRand: >= 16 TiB.
 *
 * MWC is rather famous algorithm developed by G. Marsaglia, it is an
 * essentially LCG with prime modulo in a specific form that allows very
 * fast high precision arithmetics.
 *
 * \f$ m = ab - 1 \f$ (where \f$b = 2^{31}\f$ for this implementation,
 * also \f$ a < b \f$)
 *
 * The interal state of the corresponding LCG is \f$ u = bc + x \f$ where c is
 * the carry, the x is the lower part of the multiplication result.
 * We can use the \f$ a \pm m \mod m = a \mod m \f$ formula to prove
 * the connection:
 *
 * \f[
 * a(bc + x) \mod m = (abc + ax) \mod m = \left(ab(c - 1) + ax + 1\right) \mod m =
 * ... = \left( ax + c \right) \mod m = ax + c.
 * \f]
 * 
 * mod m was excluded due to restrictions on initialization.
 *
 * References:
 *
 * 1. George Marsaglia. Random Number Generators // Journal of Modern Applied
 *    Statistical Methods. 2003. V. 2. N 1. P. 2-13.
 *    https://doi.org/10.22237/jmasm/1051747320
 * 2. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 3. https://github.com/lpareja99/spectral-test-knuth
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

#define PRNG_NAME "mwc63x2"

#define MASK32 0xFFFFFFFF

/**
 * MWC63x2 state.
 */
typedef struct {
    int64_t mwc1;
    int64_t mwc2;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const int64_t A0 = 1073100393, A1 = 1073735529;
    // static const int64_t A0 = 4005, A1 = 3939; // Bad multipliers
    // MWC 1 iteration
    const int64_t c1 = obj->mwc1 >> 32, x1 = obj->mwc1 & MASK32;
    obj->mwc1 = A0 * x1 + c1;
    // MWC 2 iteration
    const int64_t c2 = obj->mwc2 >> 32, x2 = obj->mwc2 & MASK32;
    obj->mwc2 = A1 * x2 + c2;
    // Output function
    int64_t out = (x1 + x2 + c1 + c2) & MASK32;
    return (uint32_t) out;
}

static inline void prng_seed(prng_state_t *obj)
{
    // Seeding: prevent (0,0) and (?,0xFFFF)
    do {
        obj->mwc1 = (int64_t) (0x123456789ABCDEFull >> 24);
    } while (obj->mwc1 == 0);
    do {
        obj->mwc2 = (int64_t) (0x987654321FEDCBAull >> 24);
    } while (obj->mwc2 == 0);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

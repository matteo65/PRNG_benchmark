/**
 * prng_mrg32k3a.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MRG32k3a pseudorandom number generator.
 *
 * It consists of two multiple recurrence generators:
 * \f[
 * \begin{cases}
 * x_{1,n} = 1403580 x_{n-2} - 810728 x_{n-3} \mathop{\mathrm{mod}} m_1 \\
 * x_{2,n} = 527612 x_{n-1} - 1370589 x_{n-3} \mathop{\mathrm{mod}} m_2 \\
 * \end{cases}
 * \f]
 * where \f$ m_1 = 2^{32} - 209 \f$ and \f$ m_2 = 2^{32} - 22853 \f$ are
 * primes sligtly less than \f$ 2^{32} \f$.
 *
 * Output is obtained from a combination of \f$ x_{1,n} \f$ and \f$ x_{2,n} \f$:
 *
 * \f[
 *   x_{n} = x_{1,n} - x_{2,n} \mathop{\mathrm{mod}} {m_1}
 * \f]
 *
 * The original implementation by P.L'Ecuyer was designed in the era of
 * 32-bit computers and uses IEEE-754 doubles to work with signed integers
 * less than \f$ 2^{53} \f$. This module uses signed 64-bit integers instead.
 *
 * References:
 *
 * 1. L'Ecuyer P. Good Parameters and Implementations for Combined Multiple
 *    Recursive Random Number Generators // Operations Research. 1999. V.47.
 *    N 1. P.159-164. https://doi.org/10.1287/opre.47.1.159
 * 2. https://www-labs.iro.umontreal.ca/~simul/rng/MRG32k3a.c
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

#define PRNG_NAME "mrg32k3a"

/**
 * MRG32k3a PRNG state.
 * Buffers are organized the next way:
 * \f[
 *   [x_{n-3} x_{n-2} x_{n-1}]
 * \f]
 * The seeds for s1 and s2 must be in [0, m1 - 1] and not all 0. 
 */
typedef struct {
    uint32_t s1[3]; ///< Component 1
    uint32_t s2[3]; ///< Component 2
} prng_state_t;

static const int64_t m1 = 4294967087ll; ///< Prime modulus \f$ 2^{32} - 209 \f$
static const int64_t m2 = 4294944443ll; ///< Prime modulus \f$ 2^{32} - 22853 \f$

/**
 * The multiplicative recursive generator.
 * Resembles LCG, based on the relationship:
 *
 * \f[
 *   x_n = a x_{n - r} - b x_{n - q} \mod m
 * \f]
 * where m is a prime slightly less than \f$ 2^{32} \f$.
 * 
 * @param ind_a  Used for r = 3 - ind_a
 * @param ind_b  Used for q = 3 - ind_b
 */
static inline int64_t component(uint32_t *s,
    const int64_t a, const size_t ind_a,
    const int64_t b, const size_t ind_b,
    const int64_t m)
{
    const int64_t p = (a * (int64_t) s[ind_a] - b * (int64_t) s[ind_b] + b*m) % m;
    s[0] = s[1];
    s[1] = s[2];
    s[2] = (uint32_t) p;
    return p;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s1[0] = 123456789;
    obj->s1[1] = 234567891;
    obj->s1[2] = 345678912;
    obj->s2[0] = 456789123;
    obj->s2[1] = 567891234;
    obj->s2[2] = 678912345;
}

/**
 * Returns the 32-bit integer in the \f$ [1; m1] \f$ range.
 * It will systematically fail the `FPF-14+6/16:cross` test
 * from PractRand at 4 TiB sample. The failure is systematic and reproducible.
 * Renormalization is recommended before its usage.
 */
static inline uint32_t prng_state_t_get_u32_raw(prng_state_t *obj)
{
    static const int64_t a12  = 1403580ll, a13n = 810728ll;
    static const int64_t a21  = 527612ll,  a23n = 1370589ll;
    const int64_t p1 = component(obj->s1, a12, 1, a13n, 0, m1);
    const int64_t p2 = component(obj->s2, a21, 2, a23n, 0, m2);
    const int64_t u = (p1 <= p2) ? (p1 - p2 + m1) : (p1 - p2);
    return (uint32_t) u;
}

/**
 * Renormalizes the \f$ [1; m1] \f$ interval to the
 * \f$ [0; 2^{32}-1]\f$ interval.
 * It uses the next formula for renormalization:
 *
 * \f[
 * x = (u - 1) \frac{2^{32} - 1}{m_1 - 1} = (u - 1) + c \frac{u - 1}{2^{55}}
 * \f]
 *
 * The `c` coefficient is an integer and bitwise shifts are used instead
 * of division.
 *
 * The code to test the conversion formula:
 *
 *    #include <stdio.h>
 *    #include <stdint.h>
 *    static const int64_t m1 = 4294967087ll;
 *    static inline uint32_t conv_int(uint32_t x) {
 *        return x + ((1753219158U * (uint64_t) x) >> 55);
 *    }
 *    int main() {
 *        for (uint32_t x = 0; x < (uint32_t) m1; x++) {
 *            if (x < 20 || x > (uint32_t) (m1 - 20)) {
 *                printf("%X %X\n",
 *                    (unsigned int) x, (unsigned int) conv_int(x));
 *            }
 *        }
 *    }
 *
 * Python 3.x code to find the coefficients:
 *
 *    from fractions import Fraction
 *    m1 = 4294967087
 *    coeff = Fraction(2**32 - 1, m1 - 1)
 *    base = 2**55
 *    ifr = int((coeff - 1) * base) + 1
 *    coeff_approx = 1 + Fraction(ifr, base)
 *    print(float(coeff_approx - coeff))
 *    print(ifr)
 *    print(ifr * 2**32 / 2**64)
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t r = prng_state_t_get_u32_raw(obj) - 1;
    const uint32_t x = (uint32_t) (r + ((1753219158U * (uint64_t) r) >> 55));
    return x;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

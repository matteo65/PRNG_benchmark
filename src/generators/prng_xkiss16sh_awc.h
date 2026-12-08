/**
 * prng_xkiss16sh_awc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * XKISS16/AWC is a 16-bit modificaiton of 32-bit KISS algorithm
 * (2007 version) by G. Marsaglia with parameters tuned by A.L. Voskov.
 * The initial 32-bit version [5] with slightly altered parameters
 * is known as JKISS32 (see the paper by David Jones [7]). The next changes
 * were made to adapt the algorithm to 16-bit CPUs:
 *
 * 1. xorshift32 was replaced to xoroshiro32+ (the parameters are taken
 *    from [1,2]). It has too short period for the general purpose PRNG but
 *    is designed for to 16-bit register and is useful for combined PRNGs.
 * 2. AWC (add-with-carry) generator was tuned for 16-bit machines that
 *    support 16-bit addition with carry bit. It is based on the
 *    \f$ m = (2^{16})^2 + (2^{16})^1 - 1 \f$ prime and essentially an LCG
 *    with prime modulus and bad multiplier.
 * 3. Discrete Weyl sequence was made 16-bit.
 *
 * It has a period around \f$ 2^{63} \f$ that is probably too small for serious
 * simulations but is probably good enough for 16-bit PRNG designed for
 * retrocomputing.
 *
 * References:
 *
 * 1. https://forums.parallax.com/discussion/comment/1448759/#Comment_1448759
 * 2. https://github.com/ZiCog/xoroshiro/blob/master/src/main/c/xoroshiro.h
 * 3. https://groups.google.com/g/prng/c/Ll-KDIbpO8k/m/bfHK4FlUCwAJ
 * 4. https://forums.parallax.com/discussion/comment/1423789/#Comment_1423789
 * 5. George Marsaglia. Fortran and C: United with a KISS. 2007.
 *    https://groups.google.com/g/comp.lang.fortran/c/5Bi8cFoYwPE
 * 6. George Marsaglia, Arif Zaman. A New Class of Random Number Generators //
 *    Ann. Appl. Probab. 1991. V. 1. N.3. P. 462-480
 *    https://doi.org/10.1214/aoap/1177005878
 * 7. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 8. https://talkchess.com/viewtopic.php?t=38313&start=10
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

#define PRNG_NAME "xkiss16sh_awc"

#define K16_AWC_MASK 0xFFFF
#define K16_AWC_SH 16
#define K16_WEYL_INC 0x9E39

/**
 * XKISS16/AWC state.
 */
typedef struct {
    uint16_t xs; ///< xorshift16
    uint16_t awc_x0; ///< AWC state, \f$ x_{n-1}) \f$.
    uint16_t awc_x1; ///< AWC state, \f$ x_{n-2}) \f$.
    uint16_t awc_c; ///< AWC state, carry.
    uint16_t weyl;
} prng_state_t;

static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    // xorshift16
    // https://gist.github.com/t-mat/8b2c183ae50480c7998f4d9ab2271b1d
    // http://www.retroprogramming.com/2017/07/xorshift-pseudorandom-numbers-in-z80.html
    obj->xs = (uint16_t) (obj->xs ^ (obj->xs << 7));
    obj->xs = (uint16_t) (obj->xs ^ (obj->xs >> 9));
    obj->xs = (uint16_t) (obj->xs ^ (obj->xs << 8));
    // AWC (add with carry) part
    uint32_t t = (uint32_t)obj->awc_x0 + (uint32_t)obj->awc_x1 + (uint32_t)obj->awc_c;
    obj->awc_x1 = obj->awc_x0;
    obj->awc_c  = (uint16_t) (t >> K16_AWC_SH);
    obj->awc_x0 = (uint16_t) (t & K16_AWC_MASK);
    obj->weyl   = (uint16_t) (obj->weyl + K16_WEYL_INC);
    // Combined output
    uint16_t awc = rotl16(obj->awc_x0, 3) ^ (obj->awc_x1);
    const uint16_t out = (uint16_t) (obj->xs + obj->weyl);
    const int rot = obj->awc_x0 & 0xF;
    return (uint16_t) (awc + rotl16(out, rot));
//    return rotl16(awc, obj->xs) + rotl16(obj->xs + obj->weyl, obj->awc_x1 & 0xF);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_get_bits(obj);
    const uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->xs = (seed >> 16) & 0xFFFF;
    if (obj->xs == 0) {
        obj->xs = 0xDEAD;
    }
    obj->weyl = 0;
    obj->awc_x0 = (uint16_t) ((seed >> 32) & 0xFFFF);
    obj->awc_x1 = (uint16_t) ((seed >> 48) & 0xFFFF);
    obj->awc_c  = (obj->awc_x0 == 0 && obj->awc_x1 == 0) ? 1 : 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

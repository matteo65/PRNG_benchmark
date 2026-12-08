/**
 * prng_tf0_64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A nonlinear PRNG based on Klimov-Shamir "crazy" T-function (tf0).
 * Klimov-Shamir T-function can be written as:
 * 
 * \f[
 * x_n = x_{n-1} + \left(x_{n-1}^2 \lor C\right) \mod 2^{64}
 * \f]
 * 
 * where the \f$C \mod 8 = 5\f$ or \f$C \mod 8 = 7\f$ condition must be
 * satisfied to achieve the full period. The `0x40000005` constant was
 * suggested by A.L. Voskov to pass BigCrush battery (TestU01).
 *
 * References:
 *
 * 1. Klimov, A., Shamir, A. (2003) A New Class of Invertible Mappings. In:
 *    Kaliski, B.S., Koç, ç.K., Paar, C. (eds) Cryptographic Hardware and
 *    Embedded Systems - CHES 2002. CHES 2002. Lecture Notes in Computer
 *    Science, vol 2523. Springer, Berlin, Heidelberg.
 *    https://doi.org/10.1007/3-540-36400-5_34
 * 2. Klimov, A., Shamir, A. (2004). Cryptographic Applications of T-Functions.
 *    In: Matsui, M., Zuccherato, R.J. (eds) Selected Areas in Cryptography.
 *    SAC 2003. Lecture Notes in Computer Science, vol 3006. Springer, Berlin,
 *    Heidelberg. https://doi.org/10.1007/978-3-540-24654-1_18
 * 3. Ali Hadipour, Seyed Mahdi Sajadieh, Raheleh Afifi. Jump index in
 *    T-functions for designing a new basic structure of stream ciphers.
 *    Cryptology ePrint Archive, Paper 2020/158. 2020.
 *    https://eprint.iacr.org/2020/158
 * 4. https://doi.org/10.1109/TIT.2006.883624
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

#define PRNG_NAME "tf0_64"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x += obj->x * obj->x | 0x40000005;
    return obj->x >> 32;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

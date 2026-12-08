/**
 * prng_ranecu.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ranecu (or CombLec88) is a combination of two 31-bit LCGs with prime
 * multipliers.
 * It is a 31-bit generator that should be tested with the
 * `--filter=uint31` key. It systematically fails the `bspace16_4d_high` test
 *
 * References:
 * 
 * 1. P. L'Ecuyer Efficient and portable combined random number generators //
 *    Communications of the ACM. 1998. V. 31. N 6. P.742-751
 *    https://doi.org/10.1145/62959.62969
 *
 * Interesting Crush results:
 *
 *           Test                          p-value
 *     ----------------------------------------------
 *     13  BirthdaySpacings, t = 4        1.6e-90
 *     ----------------------------------------------
 *     All other tests were passed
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

#define PRNG_NAME "ranecu"

typedef struct {
    int32_t s[2];
} prng_state_t;

#define MOD0 2147483563
#define MOD1 2147483399

static inline void lcg31(int32_t *s, int32_t a, int32_t m, int32_t r, int32_t q)
{
    const int32_t k0 = *s / q;
    *s = a * (*s - k0 * q) - k0 * r;
    if (*s < 0) *s += m;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    lcg31(&obj->s[0], 40014, MOD0, 12211, 53668);
    lcg31(&obj->s[1], 40692, MOD1, 3791,  52774);
    int32_t z = obj->s[0] - obj->s[1];
    if (z < 1) z += 2147483562; // 2^31 - 86
    return (uint32_t)z << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = (int32_t) (0x123456789ABCDEFull % MOD0);
    obj->s[1] = (int32_t) (0x987654321FEDCBAull % MOD1);
    if (obj->s[0] == 0) obj->s[0] = 1234567;
    if (obj->s[1] == 0) obj->s[1] = 7654321;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

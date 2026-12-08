/**
 * prng_ran2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ran2 is ranecu (or CombLec88) generator improved with Bays-Durham
 * shuffle.
 * It is a 31-bit generator that should be tested with the
 * `--filter=uint31` key. It passes the `full` battery.
 *
 * References:
 * 
 * 1. P. L'Ecuyer Efficient and portable combined random number generators //
 *    Communications of the ACM. 1998. V. 31. N 6. P.742-751
 *    https://doi.org/10.1145/62959.62969
 * 2. C. Bays, S. D. Durham. Improving a Poor Random Number Generator //
 *    ACM Transactions on Mathematical Software (TOMS). 1976. V. 2. N 1.
 *    P. 59-64. https://doi.org/10.1145/355666.355670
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

#define PRNG_NAME "ran2"

#define TBL_SIZE 32
#define TBL_INDMASK 0x1F
#define MOD0 2147483563
#define MOD1 2147483399

typedef struct {
    int32_t s[2];
    int32_t t[TBL_SIZE];
    int32_t z;
} prng_state_t;

static inline void lcg31(int32_t *s, int32_t a, int32_t m, int32_t r, int32_t q)
{
    const int32_t k0 = *s / q;
    *s = a * (*s - k0 * q) - k0 * r;
    if (*s < 0) *s += m;
}

static inline int32_t ranecu_next(prng_state_t *obj)
{
    lcg31(&obj->s[0], 40014, MOD0, 12211, 53668);
    lcg31(&obj->s[1], 40692, MOD1, 3791,  52774);
    int32_t z = obj->s[0] - obj->s[1];
    if (z < 1) z += 2147483562; // 2^31 - 86
    return z;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const int j = obj->z & TBL_INDMASK;
    obj->z = obj->t[j];
    obj->t[j] = ranecu_next(obj);
    return (uint32_t)obj->z << 1;
}

static inline void prng_seed(prng_state_t *obj)
{                                             
    obj->s[0] = (int32_t) (0x123456789ABCDEFull % MOD0);
    obj->s[1] = (int32_t) (0x987654321FEDCBAull % MOD1);
    if (obj->s[0] == 0) obj->s[0] = 1234567;
    if (obj->s[1] == 0) obj->s[1] = 7654321;
    for (int i = 0; i < TBL_SIZE; i++) {
        obj->t[i] = ranecu_next(obj);
    }
    obj->z = ranecu_next(obj);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

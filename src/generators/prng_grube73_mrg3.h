/**
 * prng_grube73_mrg3.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A very old MRG (multiple recursive generator) with 31-bit output but
 * with a large period and descent quality.
 * It uses the next recurrent formula:
 *
 * \f[
 * x_i = a_1 x_{i-1} + a_2 x_{i-2} + a_3 x_{i-3} \mod m
 * \f]
 *
 * where \f$m = 2^{31} - 1\f$ (prime modulus),
 * \f$a_1 = 518175991\f$, \f$a_2 = 510332243\f$, \f$a_3 = 71324449\f$.
 * Its period is \f$ m^3 - 1 f\f$ or approximately \f$2^{93}\f$.
 *
 * It seems that this algorithm is one of the oldest PRNGs that passes TestU01
 * batteries (SmallCrush, Crush and BigCrush), older than DES. Also it passes
 * (with `uint31` filter) at least 2 TiB in PractRand 0.96.
 *
 * References:
 *
 * 1. Grube A. Mehrfach rekursiv-erzeugte Pseudo-Zufallszahlen // Z. angew.
 *    Math. Mech. 1973. V. 53. P. 223-225. https://doi.org/10.1002/zamm.197305312116
 * 2. P. L'Ecuyer. History of uniform random number generation. 2017 Winter
 *    Simulation Conference (WSC), Las Vegas, NV, USA, 2017, pp. 202-230.
 *    https://doi.org/10.1109/WSC.2017.8247790
 *
 * How to check the coefficients:
 *
 *    import galois
 *    GFp = galois.GF(2**31 - 1)
 *    poly_to_test = galois.Poly([71_324_449, 510_332_243, 518_175_991, -1], field=GFp)
 *    is_primitive = poly_to_test.is_primitive()
 *    print(f"Is {poly_to_test} primitive? {is_primitive}")
 *
 *    GFp = galois.GF(2**31 - 1)
 *    poly_to_test = galois.Poly([1, -518_175_991, -510_332_243, -71_324_449], field=GFp)
 *    is_primitive = poly_to_test.is_primitive()
 *    print(f"Is {poly_to_test} primitive? {is_primitive}")
 *
 * grube73_mrg was designed by A. Grube.
 *
 * 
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

#define PRNG_NAME "grube73_mrg3"

typedef struct {
    uint32_t s[3];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a[3] = {518175991, 510332243, 71324449};
    uint64_t s_new = a[0]*obj->s[0] + a[1]*obj->s[1] + a[2]*obj->s[2];
    const uint32_t q = (uint32_t) (s_new & 0x7FFFFFFF);
    const uint32_t p = (uint32_t) (s_new >> 31);
    s_new = p + q;
    if (s_new >= 0x7FFFFFFF) {
        s_new -= 0x7FFFFFFF;
    }
    obj->s[2] = obj->s[1];
    obj->s[1] = obj->s[0];
    obj->s[0] = (uint32_t) s_new;
    return s_new << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    seeds_to_array_u32(obj->s, 3);
    for (int i = 0; i < 3; i++) {
        obj->s[i] &= 0x7FFFFFFF;
        if (obj->s[i] == 0 || obj->s[i] == 0x7FFFFFFF) {
            obj->s[i] = 1;
        }
    }
}

/**
 * The test is based on the values obtained from the next Python script:
 * The used script:
 *
 *    a, s = [518175991, 510332243, 71324449], [1, 2, 3]
 *    for i in range(0, 10_000_000):
 *        s_new = (a[0]*s[0] + a[1]*s[1] + a[2]*s[2]) % (2**31 - 1)
 *        s = [s_new, s[0], s[1]]
 *    print(s[0] << 1)
 */

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

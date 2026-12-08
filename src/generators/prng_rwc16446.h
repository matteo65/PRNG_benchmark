/**
 * prng_rwc16446.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 64-bit RWC generator with a large lag (256) and base \f$2^{64}\f$.
 * Has the period around \f$ 2^{16446} \f$ (\f$ \sim 2^{16446.565} \f$).
 * This PRNG was designed by A.L. Voskov. It uses the next recurrent
 * formula:
 *
 * \f[
 * u_i = a x_{i-256} + x_{i-255} + c_{i-1}
 * \f]
 *
 * \f[
 * c_i = \left\lfloor \dfrac{u_i}{b} \right\rfloor;~
 * x_i = u_i \mod b
 * \f]
 *
 * where \f$ b = 2^{64} \f$. It is optimized for 64-bit CPUs and is usually
 * fairly fast, around 0.25-0.3 cpb.
 *
 * References:
 *
 * 1. G. Marsaglia. Yet another PRNG. 01-AUG-1994.
 *    https://groups.google.com/g/sci.stat.math/c/p7aLW3TsJys
 * 2. M. Goresky, A. Klapper. Efficient multiply-with-carry random number
 *    generators with maximal period // ACM Trans. Model. Comput. Simul. 2003.
 *    V. 13. N 4. P. 310-321. https://doi.org/10.1145/945511.945514
 *
 * Note: both \f$ m \f$ and all \f$ m - 1 \f$ cofactors were proven to be prime
 * by means of Primo 4.3.3, see the misc/mwc2110_cert directory.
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

#define PRNG_NAME "rwc16446"

#define RWC16446_LAG 256
#define RWC16446_LAGMASK 0xFF

/**
 * RWC16446 PRNG state.
 */
typedef struct {
    uint64_t x[RWC16446_LAG]; ///< Generated values
    uint64_t c; ///< Carry
    unsigned int i; ///< Current position in the buffer
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 0xbd4e5d1a2d5969e5U; // 13640942688363178469 
    const unsigned int j = (obj->i + 1) & RWC16446_LAGMASK;
    const uint64_t x = obj->x[obj->i], y = obj->x[j]; // x_{n-256}, x_{n-255}
    uint64_t new_hi, new_lo;
    new_lo = unsigned_muladd128(a, x, y, &new_hi);
    unsigned_add128(&new_hi, &new_lo, obj->c);
    obj->x[obj->i] = new_lo;
    obj->c = new_hi;
    obj->i = j;
    return new_lo;
}

/**
 * Initializes the generator using the supplied 128-bit seed.
 * The seed is expanded by means of a simple nonlinear PRNG
 * with subsequent "warmup" stage to decorrelate the PRNG copies.
 * The nonlinear PRNG is based on Klimov-Shamir "crazy" T-function with some
 * ad-hoc scrambler. The empirical quality is fairly good.
 */
static void prng_state_t_init(prng_state_t *obj, const uint64_t seed[2])
{
    obj->i = RWC16446_LAG;
    obj->c = 1234567890U; // Must be less than the multiplier
    // Seed expansion using the next PRNG:
    //obj->x = obj->x + (obj->x * obj->x | (2**62 + 5));
    uint64_t hi = seed[0], lo = seed[1];
    for (int i = 0; i < RWC16446_LAG; i++) {
        umuladd_128x128p64w(hi, lo, &hi, &lo, 0); // x*x
        lo |= (1ULL << 62) + 5ULL; // (x*x) | C
        const uint64_t hi_old = hi; // x += x*x | C
        unsigned_add128(&hi, &lo, lo); hi += hi_old;
        // Scrambler
        const uint64_t u = hi ^ (hi >> 32);
        obj->x[i] = u ^ rotl64(u, 17) ^ rotl64(u, 53);
    }
    // Warmup
    for (int i = 0; i < RWC16446_LAG * RWC16446_LAG; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed[2];
    seed[0] = 0x123456789ABCDEFull;
    seed[1] = 0x987654321FEDCBAull;
    prng_state_t_init(obj, seed);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

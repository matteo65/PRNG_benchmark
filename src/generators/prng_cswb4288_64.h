/**
 * prng_cswb4288_64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * CSWB4288 generator by G. Marsaglia: 64-bit version.
 * It is a complementary subtract-with-borrow generator based on
 * the next recurrent formula:
 * \f[
 * x_n = (2^{64} - 1) - x_{n-2144} - x_{n-2080} - c_{n-1} \mod 2^{64}
 * \f]
 * \f[
 * c_n = \begin{cases}
 * 1 & \textrm{ if } x_{n-2144} - x_{n-2080} - c_{n-1} < 0
 * 0 & \textrm{ if } x_{n-2144} - x_{n-2080} - c_{n-1} \ge 0
 * \end{cases}
 * \f]
 * It is based on the next prime:
 * \f[
 * p = 2^{137216} - 2^{133120} + 1 = b^{4288} - b^{4160} + 1 = B^{2144} - B^{2080} + 1.
 * \f]
 * where \f$ b=2^32 \f$ and \f$ B = 2^{64} \f$.
 *
 * The behaviour is similar to the original 32-bit version of CSWB4288. It fails
 * `gap16_count0`, `bspace64_1d`, `bspace32_2d`, `bspace32_2d_high` tests that
 * still makes it too flawed for scientific/engineering applications.
 *
 * References:
 * 
 * 1. G. Marsaglia. An interesting new RNG.
 *    https://www.thecodingforums.com/threads/an-interesting-new-rng.727086/
 * 2. Shu Tezuka, Pierre L'Ecuyer, Raymond Couture. On the lattice structure
 *    of the add-with-carry and subtract-with-borrow random number generators //
 *    // ACM Transactions on Modeling and Computer Simulation (TOMACS). 1993.
 *    V. 3. N 4. P. 315 - 331. https://doi.org/10.1145/159737.159749
 * 3. George Marsaglia, Arif Zaman. A New Class of Random Number Generators //
 *    Ann. Appl. Probab. 1991. V. 1. N.3. P. 462-480
 *    https://doi.org/10.1214/aoap/1177005878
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

#define PRNG_NAME "cswb4288_64"

#define CSWB64_LAGR 2144
#define CSWB64_LAGS 2080

/**
 * CSWB4288/64 state.
 */
typedef struct {
    uint64_t q[CSWB64_LAGR];
    unsigned int c;
    int ind;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->ind < CSWB64_LAGR) {
        return obj->q[obj->ind++];
    } else {
        for (int i = 0; i < CSWB64_LAGS; i++) {
            const uint64_t t = obj->q[i];
            const uint64_t h = obj->q[i + (CSWB64_LAGR - CSWB64_LAGS)] + obj->c;
            obj->c = t < h;
            obj->q[i] = h - t - 1;
        }
        for (int i = CSWB64_LAGS; i < CSWB64_LAGR; i++) {
            const uint64_t t = obj->q[i];
            const uint64_t h = obj->q[i - CSWB64_LAGS] + obj->c;
            obj->c = t < h;
            obj->q[i] = h - t - 1;
        }
        obj->ind = 1;
        return obj->q[0];
    }
}

/**
 * Initialize the generator state using SuperDuper64 PRNG.
 * The original 32-bit version of CSWB4288 uses a later version
 * of SuperDuper32.
 */
static void prng_state_t_init(prng_state_t *obj, uint64_t xcng, uint64_t xs)
{
    for (int i = 0; i < CSWB64_LAGR; i++) {
        xcng = 6906969069ull * xcng + 1234567ull;
        xs ^= (xs << 13);
        xs ^= (xs >> 17);
        xs ^= (xs << 43);
        obj->q[i] = xcng + xs;
    }
    obj->c = 0;
    obj->ind = CSWB64_LAGR;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed1 = 0x123456789ABCDEFull;
    uint64_t seed2 = 0x987654321FEDCBAull;
    prng_state_t_init(obj, seed1, seed2);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

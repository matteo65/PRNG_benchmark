/**
 * prng_tt800.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * TT800 is a twisted GFSR generator (essentially LFSR), its period
 * is \f$ 2^{800} - 1 \f$.
 * It has a maximal period for LFSR, also there are two versions
 * of TT800: from 1994 and from 1996 (with the improved tempering). The
 * original 1994 version fails some statistical tests such as `hamming_distr`
 * and `gap16_count0`. This program implements the later version that
 * battery.
 *
 * The LFSR core of TT800 can be represented as the next recurrent formula:
 *
 * \f[
 * x_{i+n} = x_{i+m} \oplus x_{i} A
 * \f]
 *
 * where x is the the bit ROW vector and A is the bit matrix, \f$\oplus\f$
 * is bitwise XOR. The entire structure strongly resembles xorshift128
 * or xorshift160.
 *
 * Note: if you want to verify the period of TT800 then undefine the
 * `TT800_USE_BUF` macro: it will enable the slower `NOBUF` version that
 * doesn't use `pos` variable. The verification by means of the `lfsr`
 * battery was successful.
 *
 * References:
 *
 * 1. Matsumoto M. and Kurita Y. Twisted GFSR generators //
 *    ACM Trans. Model. Comput. Simul. 1992. V 2. N 3. P. 179-194.
 *    https://doi.org/10.1145/146382.146383
 * 2. Matsumoto M. and Kurita Y. Twisted GFSR generators II //
 *    ACM Trans. Model. Comput. Simul. 1994. V.4. N 3. P. 254�266
 *    https://doi.org/10.1145/189443.189445
 * 3. https://docs.rs/crate/gsl_rust/0.7.4/source/gsl/rng/tt.c
 * 4. https://github.com/ampl/gsl/blob/master/rng/tt.c
 *
 * TT800 PRNG was designed by Matsumoto M. and Kurita Y.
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

#define PRNG_NAME "tt800"

#define TT800_N 25
#define TT800_M 7
#define TT800_USE_BUF

#ifdef TT800_USE_BUF
#define TT800_NAME "TT800"
#else
#define TT800_NAME "TT800_NOBUF"
#endif

typedef struct {
    uint32_t x[TT800_N];
#ifdef TT800_USE_BUF
    int pos;
#endif
} prng_state_t;

static inline uint32_t tt800_mat(uint32_t x)
{
    return ((x & 0x1) == 0) ? (x >> 1) : ((x >> 1) ^ 0x8ebfd028); // a
}

/**
 * Initialize the TT800 example using a 64-bit seed.
 * Expands a 64-bit seed using the scrambled upper 32 bits of
 * 64-bit Klimov-Shamir "crazy" T-function TF0. It allows to avoid zeroland
 * and low quality output at the beginning of the output sequence. The entire
 * procedure resembles an initialization of MT19937 but uses a nonlinear
 * transformation that has a proven full period.
 *
 * It also uses a simple 64-bit LFSR (xorrot64) to decorrelate seeds with
 * differences only in higher bits (remember about T-function)
 */
static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    expand_seed64_to_u32(obj->x, TT800_N, seed);
#ifdef TT800_USE_BUF
    obj->pos = TT800_N;
#endif
}

static inline uint32_t prng_state_t_next(prng_state_t *obj)
{
#ifdef TT800_USE_BUF
    uint32_t *x = obj->x;
    // Refresh the generator state (generate N words)
    if (obj->pos == TT800_N) {
        for (int i = 0; i < TT800_N - TT800_M; i++) {
            x[i] = x[i + TT800_M] ^ tt800_mat(x[i]);
        }
        for (int i = TT800_N - TT800_M; i < TT800_N; i++) {
            x[i] = x[i + (TT800_M - TT800_N)] ^ tt800_mat(x[i]);
        }
        obj->pos = 0;
    }
    uint32_t u = x[obj->pos++];
#else
    uint32_t u = obj->x[TT800_M] ^ tt800_mat(obj->x[0]);
    for (int i = 0; i < TT800_N - 1; i++) {
        obj->x[i] = obj->x[i + 1];
    }
    obj->x[TT800_N - 1] = u;
#endif
    // Tempering
    u ^= (u << 7)  & 0x2b5b2500; // s, b
    u ^= (u << 15) & 0xdb8b0000; // t, c
    u ^= u >> 16; // Added in the 1996 version
    return u;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return prng_state_t_next(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#undef TT800_N
#undef TT800_M
#undef TT800_USE_BUF
#undef TT800_NAME
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

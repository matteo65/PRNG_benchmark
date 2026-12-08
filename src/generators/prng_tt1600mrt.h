/**
 * prng_tt1600mrt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * TT1600mrt is scrambled version of T1600, a twisted GFSR generator
 * (essentially LFSR), its period is \f$ 2^{1600} - 1 \f$.
 * It has a maximal period for LFSR, but the original articles [1,2]
 * don't suggest any tempering. So some custom non-linear bijective tampering
 * was added.
 *
 * The LFSR core of TT1600mrt can be represented as the next recurrent formula:
 *
 * \f[
 * x_{i+n} = x_{i+m} \oplus x_{i} A
 * \f]
 *
 * where x is the the bit ROW vector and A is the bit matrix, \f$\oplus\f$
 * is bitwise XOR. The entire structure strongly resembles xorshift128
 * or xorshift160.
 *
 * Note: if you want to verify the period of TT1600mrt then undefine the
 * `TT1600_USE_BUF` macro: it will enable the slower `NOBUF` version that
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
 * T1600 PRNG was designed by Matsumoto M. and Kurita Y.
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

#define PRNG_NAME "tt1600mrt"

#define TT1600_N 25
#define TT1600_M 3
#define TT1600_USE_BUF

#ifdef TT1600_USE_BUF
#define TT1600_NAME "TT1600mrt"
#else
#define TT1600_NAME "TT1600mrt_NOBUF"
#endif

typedef struct {
    uint64_t x[TT1600_N];
#ifdef TT1600_USE_BUF
    int pos;
#endif
} prng_state_t;

static inline uint64_t tt1600_mat(uint64_t x)
{
    return ((x & 0x1) == 0) ? (x >> 1) : ((x >> 1) ^ 0xB380C13AA838387E); // a
}

/**
 * Initialize the TT1600 example using a 64-bit seed.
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
    expand_seed64_to_u64(obj->x, TT1600_N, seed);
#ifdef TT1600_USE_BUF
    obj->pos = TT1600_N;
#endif
}

static inline uint64_t prng_state_t_next(prng_state_t *obj)
{
#ifdef TT1600_USE_BUF
    uint64_t *x = obj->x;
    // Refresh the generator state (generate N words)
    if (obj->pos == TT1600_N) {
        for (int i = 0; i < TT1600_N - TT1600_M; i++) {
            x[i] = x[i + TT1600_M] ^ tt1600_mat(x[i]);
        }
        for (int i = TT1600_N - TT1600_M; i < TT1600_N; i++) {
            x[i] = x[i + (TT1600_M - TT1600_N)] ^ tt1600_mat(x[i]);
        }
        obj->pos = 0;
    }
    uint64_t u = x[obj->pos++];
#else
    uint64_t u = obj->x[TT1600_M] ^ tt1600_mat(obj->x[0]);
    for (int i = 0; i < TT1600_N - 1; i++) {
        obj->x[i] = obj->x[i + 1];
    }
    obj->x[TT1600_N - 1] = u;
#endif
    // Tempering/scrambler/output function
    u = rotl64(6906969069U * u, 11);
    u += (u * u | 0x40000005);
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

#undef TT1600_N
#undef TT1600_M
#undef TT1600_USE_BUF
#undef TT1600_NAME
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

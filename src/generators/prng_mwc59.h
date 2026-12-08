/**
 * prng_mwc59.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Multiply-with-carry generator that uses only 59 bits of state, its
 * period is only \f$2^{57.996} \f$.
 * This file contains three version of the generator:
 *
 * `sc2`, a strong scrambler.
 *
 * It is interesting that the `sc1` modification passes BigCrush:
 *
 *    ========= Summary results of BigCrush(mt) =========
 *
 *     Version:                      TestU01 1.2.3
 *     Generator:                    mwc59_sc1
 *     Number of statistics:         160
 *     Total CPU time (all cores):   03:55:26.578
 *     Elapsed time:                 00:50:43.329
 *     p-values checksum:            0x4BBBB3DC55AD1A89
 *
 *     All tests were passed
 *
 * MWC is a special form of multiplicative congruential generator with the
 * multiplier \f$a\f$ and prime modulus \f$m = ab - 1\f$.
 *
 * Spectral test results for the linear core:
 *
 *     a = 133850370; m = 574882961707499519
 *       t = 2; mu = .0979; fd = .1642; log2(v) = 26; v2 = 17915921549136901
 *       t = 3; mu = .0024; fd = .0740; log2(v) = 16; v2 = 4771303753
 *       t = 4; mu = 2.8084; fd = .7303; log2(v) = 14; v2 = 571993575
 *       t = 5; mu = 2.2726; fd = .6866; log2(v) = 11; v2 = 9076642
 *       t = 6; mu = 1.3809; fd = .6219; log2(v) = 9; v2 = 535576
 *       t = 7; mu = 3.2477; fd = .7042; log2(v) = 8; v2 = 106574
 *       t = 8; mu = 5.1608; fd = .7286; log2(v) = 7; v2 = 29240
 *       Merit = .0740; Merit_H = .3709
 *
 * The \f$f_2\f$ and \f$f_3\f$ values are in a perfect agreement with [1].
 *
 * References:
 * 
 * 1. Sebastiano Vigna. Scrambled Multiply-with-Carry Pseudorandom Number Generators
 *    https://arxiv.org/abs/2610.27313
 * 2. https://github.com/erlang/otp/blob/master/lib/stdlib/src/rand.erl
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

#define PRNG_NAME "mwc59"

#define MWC59_A      0x7FA6502U
#define MWC59_MASK32 0xFFFFFFFFU

/**
 * MWC59 state.
 */
typedef struct {
    uint64_t data;
} prng_state_t;

/////////////////////////////////////////
///// Version with strong scrambler /////
/////////////////////////////////////////

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = obj->data ^ (obj->data << 4);
    x ^= x << 27;
    x = (x >> 27) & MWC59_MASK32;
    obj->data = MWC59_A * (obj->data & MWC59_MASK32) + (obj->data >> 32);
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->data = 0x123456789ABCDEFull & 0x3FFFFFFFFFFFFFF;
    if (obj->data == 0) {
        obj->data = 0x123456789;
    }
}

#undef MWC59_A
#undef MWC59_MASK32

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

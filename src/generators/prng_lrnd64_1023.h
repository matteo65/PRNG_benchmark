/**
 * prng_lrnd64_1023.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple LFSR generator with 1024 bits of state and based on
 * 64-bit arithmetics. Fails linear complexity and matrix rank tests.
 * It is based on the next recurrent formula:
 *
 * \f[
 * b_{j+1024} = b_{j+512} + b_{j+128} + b_{j+8} + b_{j+1}
 * \f]
 *
 * where b are bits and + is addition modulo 2 (i.e. XOR). This optimized
 * implementation works with 64-bit chunks and a circular buffer.
 *
 * References:
 *
 * 1. M.V. Iakobovski, M.A. Kornilina, M.N. Voroniuk. The Scalable GPU-based
 *    Parallel Algorithm for Uniform Pseudorandom Number Generation", in
 *    "Proceedings of the Second International Conference on Parallel,
 *    Distributed, Grid and Cloud Computing for Engineering", Civil-Comp Press,
 *    Stirlingshire, UK, Paper 23, 2011. http://dx.doi.org/10.4203/ccp.95.23
 * 2. М.Н. Воронюк, М.В. Якобовский. Адаптация алгоритмов моделирования
 *    динамических процессов фильтрации в перколяционных решетках для
 *    графических ускорителей // Математическое моделирование. 2012.
 *    Т. 24. N 12. С. 78--85. http://mi.mathnet.ru/mm3227
 * 3. https://itprojects.narfu.ru/grid/materials2015/Yacobovskii.pdf
 *
 * M.A. Kornilina and M.N. Voroniuk.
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

#define PRNG_NAME "lrnd64_1023"

/**
 * LRnd64-1023 PRNG state.
 */
typedef struct {
    uint64_t w[16];
    int8_t w_pos;
} prng_state_t;


static inline uint64_t prng_next(prng_state_t *obj)
{
    int8_t ind = obj->w_pos;
    int8_t ind_next = (ind + 1) & 0xF;
    uint64_t w0 = obj->w[ind];
    uint64_t w1 = obj->w[ind_next];
    uint64_t w2 = obj->w[(ind + 2) & 0xF];
    uint64_t w8 = obj->w[(ind + 8) & 0xF];
    // b_{j+1024} = b_{j+512} + b_{j+128} + b_{j+8} + b_{j+1}
    uint64_t w16 = w8 ^ w2 ^ ((w0 >> 8) ^ (w1 << 56)) ^ ((w0 >> 1) ^ (w1 << 63));
    obj->w[ind] = w16;
    obj->w_pos = ind_next;
    return w16;
}

static inline void prng_seed(prng_state_t *obj)
{
    for (size_t i = 0; i < 16; i++) {
        obj->w[i] = i + 0x123456789ABCDEFull;
    }
    obj->w_pos = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

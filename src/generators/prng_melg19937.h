/**
 * prng_melg19937.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of MELG19937-64: a GFSR that resembles Mersenne
 * Twister.
 * Test values were obtained from the reference implementation
 * provided by the authors [2]. This module is a simplified version of it.
 * It doesn't include transition matrix but all global variables were removed.
 *
 * References:
 *
 * 1. Hasare S., Kimoto T. Implementing 64-bit Maximally Equidistributed
 *    F2-Linear Generators with Mersenne Prime Period // ACM Trans. Math.
 *    Softw. 2018. V. 44. N 3. ID 30. 11 pages. https://doi.org/10.1145/3159444
 * 2. https://github.com/sharase/melg-64
 *
 * (c) 2021 Shin Harase (Ritsumeikan University, harase @ fc.ritsumei.ac.jp),
 * Takamitsu Kimoto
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

#define PRNG_NAME "melg19937"

#define NN 311 // N-1
#define MM 81 // M
#define MATRIX_A 0x5c32e06df730fc42ULL
#define P 33 // W-r
#define W 64
#define MASKU (0xffffffffffffffffULL << (W-P))
#define MASKL (~MASKU)
#define MAT3NEG(t, v) (v ^ (v << ((t))))
#define MAT3POS(t, v) (v ^ (v >> ((t))))
#define LAG1 19 // L
#define SHIFT1 16 // s_3
#define MASK1 0x6aede6fd97b338ecULL // b
#define LAG1over 292 // NN-LAG1

static uint64_t mag01[2]={0ULL, MATRIX_A};

typedef struct prng_state_t {
    uint64_t lung;
    uint64_t melg[NN];
    int pos;
    uint64_t (*function_p)(struct prng_state_t *obj);
} prng_state_t;

static uint64_t case_1(prng_state_t *obj);
static uint64_t case_2(prng_state_t *obj);
static uint64_t case_3(prng_state_t *obj);
static uint64_t case_4(prng_state_t *obj);

/* initializes melg[NN] and lung with a seed */
void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    for (unsigned int pos = 0; pos < NN; pos++) {
        obj->melg[pos] = seed;
        seed = (6364136223846793005ULL * (seed ^ (seed >> 62)) + pos + 1);
    }
    obj->lung = seed;
    obj->pos = 0;
    obj->function_p = case_1;
}

static inline uint64_t case_generic(prng_state_t *obj, int sh1, int sh2, int sh3,
    uint64_t (*new_function_p)(prng_state_t *obj))
{
    uint64_t *st = obj->melg;
    uint64_t x = (st[obj->pos] & MASKU) | (st[obj->pos+1] & MASKL);
    obj->lung = (x >> 1) ^ mag01[(int)(x & 1ULL)] ^ st[obj->pos + sh1] ^ MAT3NEG(23, obj->lung);
    st[obj->pos] = x ^ MAT3POS(33, obj->lung);
    x = st[obj->pos] ^ (st[obj->pos] << SHIFT1);
    x = x ^ (st[obj->pos + sh2] & MASK1);
    ++obj->pos;
    if (obj->pos == sh3) obj->function_p = new_function_p;
    return x;
}

static uint64_t case_1(prng_state_t *obj)
{
    return case_generic(obj, MM, LAG1, NN - MM, case_2);
}

static uint64_t case_2(prng_state_t *obj)
{
    return case_generic(obj, MM - NN, LAG1, LAG1over, case_3);
}

static uint64_t case_3(prng_state_t *obj)
{
    return case_generic(obj, MM - NN, -LAG1over, NN - 1, case_4);
}

static uint64_t case_4(prng_state_t *obj)
{
    uint64_t x = (obj->melg[NN-1] & MASKU) | (obj->melg[0] & MASKL);
    obj->lung = (x >> 1) ^ mag01[(int)(x & 1ULL)] ^ obj->melg[MM-1] ^ MAT3NEG(23, obj->lung);
    obj->melg[NN-1] = x ^ MAT3POS(33, obj->lung);
    x = obj->melg[obj->pos] ^ (obj->melg[obj->pos] << SHIFT1);
    x = x ^ (obj->melg[obj->pos - LAG1over] & MASK1);
    obj->pos = 0;
    obj->function_p = case_1;
    return x;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return obj->function_p(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

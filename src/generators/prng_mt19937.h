/**
 * prng_mt19937.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Mersenne twister (MT19937) implementation.
 * The MT19937 algorithm is developed by M. Matsumoto and
 * T. Nishimura. This implementation is based on public domain code
 * by dajobe [1].
 *
 * 1. https://github.com/dajobe/libmtwist
 * 2. http://www.math.sci.hiroshima-u.ac.jp/~m-mat/MT/emt.html
 * 3. M. Matsumoto and T. Nishimura, "Mersenne Twister: A 623-dimensionally
 *    equidistributed uniform pseudorandom number generator" // ACM Trans.
 *    on Modeling and Computer Simulation. 1998. V. 8. N 1. P.3-30.
 *    https://doi.org/10.1145/272991.272995
 * 4. Alain Schumacher and Takuji Nishimura and Makoto Matsumoto.
 *    Some Patterns of Duplications in the outputs of Mersenne Twister
 *    Pseudorandom Number Generator MT19937. 2026.
 *    https://arxiv.org/abs/2512.21678.
 * 5. Shin Harase. On the F2-linear relations of Mersenne Twister pseudorandom
 *    number generators // Mathematics and Computers in Simulation. 2014.
 *    V. 100. P. 101-113. https://doi.org/10.1016/j.matcom.2014.02.002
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

#define PRNG_NAME "mt19937"

#define MTWIST_N 624
#define MTWIST_M 397

typedef struct {
    uint32_t state[MTWIST_N];
    size_t pos;
} prng_state_t;

static inline void MT19937State_init(prng_state_t *obj, uint32_t seed)
{
    obj->pos = MTWIST_N;
    for (unsigned int i = 0; i < MTWIST_N; i++) {
        obj->state[i] = seed;
        seed = 1812433253U * (seed ^ (seed >> 30)) + (i + 1);
    }
}

static inline uint32_t mtwist_twist(uint32_t u, uint32_t v)
{
    static const uint32_t UMASK = 0x80000000U, LMASK = 0x7FFFFFFFU;
    static const uint32_t MATRIX_A  = 0x9908B0DFU;
    uint32_t x = (u & UMASK) | (v & LMASK);
    return (x >> 1) ^ (v & 1 ? MATRIX_A : 0);
}

static inline uint32_t MT19937State_next(prng_state_t *mt)
{
    if (mt->pos == MTWIST_N) {
        uint32_t *p = mt->state;
        for (int i = 0; i < MTWIST_N - MTWIST_M; i++)
            p[i] = p[i + MTWIST_M] ^ mtwist_twist(p[i], p[i + 1]);
        for (int i = MTWIST_N - MTWIST_M; i < MTWIST_N - 1; i++)
            p[i] = p[i + MTWIST_M - MTWIST_N] ^ mtwist_twist(p[i], p[i + 1]);
        p[MTWIST_N - 1] = p[MTWIST_M - 1] ^ mtwist_twist(p[MTWIST_N - 1], p[0]);
        mt->pos = 0;
    }  
    uint32_t r = mt->state[mt->pos++];
    // Tempering
    r ^= (r >> 11);
    r ^= (r << 7) & 0x9D2C5680U;
    r ^= (r << 15) & 0xEFC60000U;
    r ^= (r >> 18);
    return r;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return MT19937State_next(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    MT19937State_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

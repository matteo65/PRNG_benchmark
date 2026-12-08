/**
 * prng_r250.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of XOR-based lagged Fibbonaci generator
 * \f$ LFib(2^{32}, 250, 103 ) \f$.
 * It uses the next recurrent formula:
 * \f[
 * X_{n} = X_{n - 250} XOR X_{n - 103}
 * \f]
 *
 * This generator fails gap test, linear complexity and matrix rank tests.
 * Similar generators caused problems in 2D Ising model computation by
 * Monte-Carlo method. So it mustn't be used as a general purpose generator.
 *
 *        # Test name                    xemp              p Interpretation  
 *    -----------------------------------------------------------------------
 *        5 bspace32_1d                 37016      2.99e-117 FAIL            
 *        6 bspace32_1d_high            37177      6.07e-126 FAIL            
 *       26 gap_inv512                26512.8              0 FAIL            
 *       27 gap_inv1024                199173              0 FAIL            
 *       28 gap16_count0                   40              0 FAIL            
 *       29 hamming_distr             30.4796      2.43e-204 FAIL            
 *       37 linearcomp_high               250              0 FAIL            
 *       38 linearcomp_mid                250              0 FAIL            
 *       39 linearcomp_low                250              0 FAIL            
 *       40 matrixrank_4096            434.11       5.42e-95 FAIL            
 *       41 matrixrank_4096_low8       434.11       5.42e-95 FAIL            
 *       42 matrixrank_8192            434.11       5.42e-95 FAIL            
 *       43 matrixrank_8192_low8       434.11       5.42e-95 FAIL            
 *    -----------------------------------------------------------------------
 * 
 * References:
 *
 * 1. https://doi.org/10.1016/j.cpc.2007.10.002
 * 2. https://doi.org/10.1103/PhysRevLett.69.3382
 * 3. https://doi.org/10.1103/PhysRevE.52.3205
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

#define PRNG_NAME "r250"

#define RGEN_A 250
#define RGEN_B 103

typedef struct {
    uint32_t x[RGEN_A + 1]; ///< Ring buffer (u[0] is not used)
    int i;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x = obj->x[obj->i] ^ obj->x[obj->j];
    obj->x[obj->i] = x;
    if (--obj->i == 0) obj->i = RGEN_A;
    if (--obj->j == 0) obj->j = RGEN_A;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    // pcg_rxs_m_xs64 for initialization
    uint64_t state = 0x123456789ABCDEFull;
    for (size_t k = 1; k <= RGEN_A; k++) {
        obj->x[k] = (uint32_t) pcg_bits64(&state);
    }
    obj->i = RGEN_A; obj->j = RGEN_B;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

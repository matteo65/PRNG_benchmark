/**
 * prng_mwc8222_v2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC256 (also known as MWC8222) PRNG implementation.
 * The algorithm is developed by G.Marsaglia:
 *
 * - https://groups.google.com/g/sci.math/c/k3kVM8KwR-s/m/jxPdZl8XWZkJ
 * - George Marsaglia. Random Number Generators // Journal of Modern Applied
 *   Statistical Methods. 2003. V. 2. N 1. P. 2-13.
 *   https://doi.org/10.22237/jmasm/1051747320
 *
 * This PRNG uses the \f$ b = 2^{32} - 1 \f$ base and the next bithack
 * to implement the carry with such base:
 *
 * \f[
 * t = H\cdot 2^{32} + L = H\cdot b + \underbrace{H + L}_{=S} =
 * H\cdot b + \left(S_{hi} \cdot 2^{32} + S_{lo} \right) =
 * H\cdot b + \left(S_{hi} b + S_{hi} + S_{lo} \right)
 * \f]
 * we should also take into account that \f$S_{hi}\f$ is either 0 or 1.
 * It totally explains mysterous `two ++es` in the `if` branch.
 *
 * The period can be checked by the next Python 3.x script:
 *
 *    import sympy
 *    a, b = 1540315826, 2**32 - 1
 *    m = a*b**256 - 1
 *    print("Is prime: ", sympy.isprime(m))
 *    o = sympy.n_order(b, m)
 *    print("ord: ", o)
 *    print("ord(m) / m: ", o / m)
 *    print(f"{(o - m) / m:.15g}")
 *    print(o - m)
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

#define PRNG_NAME "mwc8222_v2"

typedef struct {
    uint32_t Q[256];
    uint32_t c;
    uint8_t pos;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 1540315826ULL;
    const uint64_t t = a * obj->Q[++obj->pos] + obj->c;
    obj->c = (uint32_t) (t >> 32);
    uint32_t x = (uint32_t) (t + obj->c);
    if (x < obj->c) {
        x++;
        obj->c++;
    }
    return obj->Q[obj->pos] = x;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    for (size_t i = 0; i < 256; i++) {
        do {
            seed += seed * seed | 0x40000005;        
            obj->Q[i] = (uint32_t) (seed >> 32);
        } while (obj->Q[i] == 0xFFFFFFFFU);
    }
    obj->c = 123U;
    obj->pos = (uint8_t) 255U;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

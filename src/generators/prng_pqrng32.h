/**
 * prng_pqrng32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A nonlinear 32-bit generator with an invertible mapping.
 * This PRNG is developed by Karl-Uwe Frank and is based
 * on a nonlinear invertible mapping.
 *
 * It is based on the next formula:
 *
 * \f[
 * x_n = \left(x_{n-1} \oplus r\right) p \mod 2^{32}
 * \f]
 *
 * The author recommends the \f$ r \mod 8 = 5 \f$ and \f$ p \mod 8 = 3 \f$
 * constraints but from [3,4] it can be concluded that the milder constraints
 * \f$ r \mod 2 = 1 \f$ and \f$ p \mod 4 = 3 \f$ are enough.
 *
 * References:
 *
 * 1. http://www.freecx.co.uk/pqRNG/
 * 2. https://groups.google.com/g/sci.crypt.random-numbers/c/55AFQvcsaoU
 * 3. https://www.mi-ras.ru/obs_sem/2005/051117/ana_r.pdf
 * 4. V. S. Anachin. Uniformly distributed sequences of p-adic integers //
 *    Mathematical Notes. 1994. V. 55. P. 109�133.
 *    https://doi.org/10.1007/BF02113290
 *
 * The next empirical test proves the full period of this generator
 * (only for the 32-bit version):
 *
 *    #include <stdio.h>
 *    #include <stdint.h>
 *    int main() {
 *        long long ctr = 0;
 *        static const uint32_t r = 5;//0x517CC1B5; // (mod 8 = 5)
 *        static const uint32_t p = 3;//0x9E3779BB; // (mod 8 = 3)
 *        uint32_t x = 0;
 *        do {
 *            x = (x ^ r) * p; ctr++;
 *            if (ctr % (1ULL << 28) == 0) printf("----\n");
 *        } while (x != 0);
 *        printf("%lld\n", ctr);
 *        return 0;
 *    }
 *
 * on invertible mappings suggested by V. S. Anashin.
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

#define PRNG_NAME "pqrng32"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t r = 0x517CC1B5; // (mod8 = 5)
    static const uint32_t p = 0x9E3779BB; // (mod8 = 3)
    obj->x = (obj->x ^ r) * p;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

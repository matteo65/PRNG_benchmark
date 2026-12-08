/** 
 * IA nonlinear generator by Bob Jenkins.
 * It is a nonlinear generator based on ideas from RC4, the 64-bit
 * modification is made by A.L. Voskov.
 *
 * References:
 *
 * 1. https://burtleburtle.net/bob/rand/isaac.html#IAcode
 *
 * Based on public domain code by Bob Jenkins.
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

#define PRNG_NAME "ia64"

#define ALPHA      (8)
#define SIZE       (1<<ALPHA)
#define ind(x)     (x&(SIZE-1))

typedef struct {
    uint64_t m[SIZE]; ///< Memory: array of SIZE ALPHA-bit terms
    uint64_t bb; ///< Previous result
    int i;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x = obj->m[obj->i];
    const uint64_t y = obj->m[ind(x)] + obj->bb;
    obj->m[obj->i] = y;                     // set m
    const uint64_t r = obj->m[ind(y>>ALPHA)] + x; // set r
    obj->bb = r;
    obj->i++;
    obj->i = ind(obj->i);
    return r;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->i = 0;
    obj->bb = 0;
    for (size_t i = 0; i < SIZE; i++) {
    seed += i;
        obj->m[i] = (uint32_t) pcg_bits64(&seed);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

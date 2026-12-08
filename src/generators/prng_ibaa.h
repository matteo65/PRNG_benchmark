/** 
 * IBAA nonlinear generator by Bob Jenkins.
 * It is a nonlinear generator based on ideas from RC4.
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

#define PRNG_NAME "ibaa"

#define ALPHA      (8)
#define SIZE       (1<<ALPHA)
#define ind(x)     ((x)&(SIZE-1))

typedef struct {
    uint32_t m[SIZE]; ///< Memory: array of SIZE ALPHA-bit terms
    uint32_t aa; ///< Accumulator
    uint32_t bb; ///< Previous result
    int i;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x = obj->m[obj->i];
    obj->aa = rotl32(obj->aa, 19) + obj->m[ind(obj->i + (SIZE/2))]; // set a
    const uint32_t y = obj->m[ind(x)] + obj->aa + obj->bb;
    obj->m[obj->i] = y;                     // set m
    const uint32_t r = obj->m[ind(y>>ALPHA)] + x; // set r
    obj->bb = r;
    obj->i++;
    obj->i = ind(obj->i);
    return r;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->i = 0;
    obj->aa = 0;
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

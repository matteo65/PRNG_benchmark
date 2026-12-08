// >= 2 TiB

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xorwow_w64"

/**
 * Xorshift320 PRNG state
 */
typedef struct {
    uint64_t x;
    uint64_t y; 
    uint64_t z;
    uint64_t w;
    uint64_t v;
    uint64_t d1;
    uint64_t d2;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const int a = 31, b = 1, c = 28;
    const uint64_t x0 = obj->x;
    uint64_t t = obj->x ^ (obj->x << a); // a
    t ^= t >> b; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = obj->v;
    obj->v = (obj->v ^ (obj->v >> c)) ^ t; // c

    const uint64_t d1 = obj->d1;
    obj->d1 = d1 + obj->d2;
    obj->d2 = d1;

    return x0 + rotl64(d1, 1);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    obj->w = 0xFEDCBA987654321ull;
    obj->v = 123123123123123;
    obj->d1 = 987987987987987;
    obj->d2 = 6567567567567567 | 0x1;
    if (obj->v == 0) { // State mustn't be all zeros
        obj->v = 0xDEADBEEF;
    }        
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

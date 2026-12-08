// https://github.com/tommyettinger/sarong/blob/master/src/main/java/sarong/PelicanRNG.java

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "pelican"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t n = obj->x++;
    n ^= rotl64(n, 17) ^ rotl64(n, 41) ^ 0xD1B54A32D192ED03U;
    n *= 0xAEF17502108EF2D9L;
    n ^= (n >> 23) ^ (n >> 31) ^ (n >> 43);
    n *= 0xDB4F0B9175AE2165L;
    n ^= n >> 28;
    return n;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

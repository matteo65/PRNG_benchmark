// does pass `express`, `brief`, `default` and `full` batteries.

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "biski64sh"
// https://github.com/danielcota/biski64/tree/main

#define GR 0x9e3779b97f4a7c15U

typedef struct {
    uint64_t last_mix;
    uint64_t mix;
    uint64_t ctr;
} prng_state_t;

// biski64 generator function
static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint64_t output = GR * obj->mix;
    uint64_t old_rot = rotl64(obj->last_mix, 39);
    obj->last_mix = obj->ctr ^ obj->mix;
    obj->mix = old_rot + output;
    obj->ctr += GR;
    return output;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->last_mix = 0;
    obj->mix = 0;
    obj->ctr = 0x123456789ABCDEFull;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

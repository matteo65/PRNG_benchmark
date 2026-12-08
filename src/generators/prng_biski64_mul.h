// does pass `express`, `brief`, `default` and `full` batteries.

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "biski64_mul"
// https://github.com/danielcota/biski64/tree/main

#define GR 0x9e3779b97f4a7c15U

typedef struct {
    uint64_t old_mix;
    uint64_t old_rot;
    uint64_t last_mix;
    uint64_t mix;
    uint64_t ctr;
    uint64_t output;    
} prng_state_t;

// biski64 generator function
static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint64_t new_mix = obj->old_rot + obj->output;
    obj->output = GR * obj->mix;
    obj->old_rot = rotl64(obj->last_mix, 39);
    obj->last_mix = obj->ctr ^ obj->mix;
    obj->mix = new_mix;
    obj->ctr += GR;
    return obj->output;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->old_mix = 0;
    obj->old_rot = 0;
    obj->last_mix = 0;
    obj->ctr = 0x123456789ABCDEFull;
    obj->output = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

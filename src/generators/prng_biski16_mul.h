// https://github.com/danielcota/biski64/tree/main

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "biski16_mul"

#define GR 0x9E37U

typedef struct {
    uint16_t last_mix;
    uint16_t mix;
    uint16_t ctr;
} prng_state_t;

// biski64 generator function
static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t output = (uint16_t) (GR * obj->mix);
    const uint16_t old_rot = rotl16(obj->last_mix, 11);
    obj->last_mix = (uint16_t) (obj->ctr ^ obj->mix);
    obj->mix = (uint16_t) (old_rot + output);
    obj->ctr = (uint16_t) (obj->ctr + GR);
    return output;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_get_bits(obj);
    const uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->last_mix = (uint16_t) 0x123456789ABCDEFull;
    obj->mix = (uint16_t) 0x987654321FEDCBAull;
    obj->ctr = (uint16_t) 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

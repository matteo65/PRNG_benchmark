// https://github.com/danielcota/biski64/tree/main

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "biski16_alt"

typedef struct {
    uint16_t loop_mix;
    uint16_t mix;
    uint16_t ctr;
} prng_state_t;

// biski64 generator function
static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t output = (uint16_t) (obj->mix + obj->loop_mix);
    const uint16_t old_loop_mix = obj->loop_mix;
    obj->loop_mix = (uint16_t) obj->ctr ^ obj->mix;
    obj->mix = (uint16_t) ( (obj->mix ^ rotl16(obj->mix, 4)) + rotl16(old_loop_mix, 9) );
    obj->ctr = (uint16_t) (obj->ctr + 0x9999U);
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
    obj->loop_mix = (uint16_t) 0x123456789ABCDEFull;
    obj->mix = (uint16_t) 0x987654321FEDCBAull;
    obj->ctr = (uint16_t) 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

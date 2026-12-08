// https://github.com/danielcota/biski64/tree/main

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "biski8_mul"

enum {
    GR = 0x9d
};

typedef struct {
    uint8_t last_mix;
    uint8_t mix;
    uint8_t ctr;
} prng_state_t;

static inline uint8_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint8_t output = (uint8_t) (GR * obj->mix);
    const uint8_t old_rot = rotl8(obj->last_mix, 3);
    obj->last_mix = (uint8_t) (obj->ctr ^ obj->mix);
    obj->mix = (uint8_t) (old_rot + output);
    obj->ctr = (uint8_t) (obj->ctr + GR);
    return output;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = prng_state_t_get_bits(obj);
    }
    return out.u32;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->last_mix = (uint8_t) 0x123456789ABCDEFull;
    obj->mix = (uint8_t) 0x987654321FEDCBAull;
    obj->ctr = (uint8_t) 0xABCDEF123456789ull;
    for (int i = 0; i < 16; i++) {
        prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

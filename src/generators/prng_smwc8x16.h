/**
 * prng_smwc8x16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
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

#define PRNG_NAME "smwc8x16"

typedef struct {
    uint8_t x[16];
    uint8_t c;
    uint8_t pos;
} prng_state_t;

static inline uint8_t get_bits8(prng_state_t *obj)
{
    static const uint16_t a = 108u;
    static const uint8_t a_lcg = 137u;
    obj->pos++;
    uint16_t p = (uint8_t) (a * (uint16_t) (obj->x[(obj->pos - 15) & 0xF]) + (uint16_t) obj->c);
    uint8_t x = (uint8_t) p;
    obj->x[obj->pos & 0xF] = x;
    obj->c = (uint8_t) (p >> 8);
    uint8_t x_prev = obj->x[(obj->pos - 1) & 0xF];
    return (uint8_t) (
        ((a_lcg * x) ^ ((x_prev << 3) | (x_prev >> 5))) + obj->x[(obj->pos - 2) & 0xF]
    );
//    x = (x << 5) | (x >> 3);
//    return (x ^ obj->x[(obj->pos - 1) & 0xF]) + obj->x[(obj->pos - 2) & 0xF];
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = get_bits8(obj);
    }
    return out.u32;    
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->c = 1;
    for (unsigned int i = 0; i < 16; i++) {
        const unsigned int sh = (i % 4) * 8;
        obj->x[i] = (uint8_t) ((seed >> sh) + i);
    }
    obj->pos = 0;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

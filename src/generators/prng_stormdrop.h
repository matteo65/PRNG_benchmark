/**
 * prng_stormdrop.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * StormDrop pseudorandom number generator.
 * It has at least two versions. The next two ones are implemented
 * in this module:
 *
 * - `--param=new`: the newer one that fails `bspace16_4d` test
 *   from `full` battery.
 * - `--param=old`: the older one that fails matrix rank tests but not linear
 *   complexity tests.
 *
 * References:
 *
 * 1. Wil Parsons. StormDrop is a New 32-Bit PRNG That Passes Statistical Tests
 *    With Efficient Resource Usage
 *    https://medium.com/@wilparsons/stormdrop-is-a-new-32-bit-prng-that-passes-statistical-tests-with-efficient-resource-usage-59b6d6d9c1a8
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

#define PRNG_NAME "stormdrop"

/**
 * StormDrop PRNG state.
 */
typedef struct {
    uint32_t entropy;
    uint32_t state[4];
} prng_state_t;

/////////////////////////////
///// The newer variant /////
/////////////////////////////

static inline uint64_t prng_next(prng_state_t *obj)
{
    // This variant fails `bspace16_4d` from `full` battery
    obj->entropy += obj->entropy << 16;
    obj->state[0] += obj->state[1] ^ obj->entropy;
    // End of variable part
    obj->state[1]++;                        
    obj->state[2] ^= obj->entropy;                 
    obj->entropy += obj->entropy << 6;             
    obj->state[3] ^= obj->state[2] ^ obj->entropy;      
    obj->entropy ^= obj->state[0] ^ (obj->entropy >> 9);
    return obj->entropy ^= obj->state[3];          
}

/////////////////////////////
///// The older variant /////
/////////////////////////////
/*
static inline uint64_t prng_next(prng_state_t *obj)
{
    // This variant fails MatrixRank (but not LinearComp) tests
    obj->entropy ^= obj->entropy << 16;            
    obj->state[0] ^= obj->entropy;                 
    obj->entropy ^= (obj->state[1] ^ obj->entropy) >> 5;
    // End of variable part
    obj->state[1]++;                        
    obj->state[2] ^= obj->entropy;                 
    obj->entropy += obj->entropy << 6;             
    obj->state[3] ^= obj->state[2] ^ obj->entropy;      
    obj->entropy ^= obj->state[0] ^ (obj->entropy >> 9);
    return obj->entropy ^= obj->state[3];          
}
*/

static inline void prng_seed(prng_state_t *obj)
{
    obj->entropy = 0x12345678;
    seeds_to_array_u32(obj->state, 4);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

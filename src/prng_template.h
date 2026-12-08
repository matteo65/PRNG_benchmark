/**
 * prng_template.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Contains the "skeleton" of a .h file that defines a PRNG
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

#define PRNG_NAME "my-prng" // <=== Set the PRNG name

typedef struct {
    // <=== Set the PRNG internal state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
	// <=== Set the PRNG function. Must return a uint64_t value
}

static inline void prng_seed(prng_state_t *obj)
{
    // <=== Set the seed
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
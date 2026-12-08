// 

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xormix64ctr"
// Hars, L., Petruska, G. Pseudorandom recursions II. J Embedded Systems 2012, 1 (2012). https://doi.org/10.1186/1687-3963-2012-1
// Hars, L., Petruska, G. Pseudorandom Recursions: Small and Fast Pseudorandom Number Generators for Embedded Applications. J Embedded Systems 2007, 098417 (2007). https://doi.org/10.1155/2007/98417
// Hars L. Hardware Bit-Mixers. Cryptology {ePrint} Archive, Paper 2017/084. https://eprint.iacr.org/2017/084}

typedef struct {
    uint64_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = (obj->ctr += 0x3779884922721DEBU);
    x = (x ^ rotl64(x, 4) ^ rotl64(x, 9)) + 0x49A8D5B36969F969U;
    x = (x ^ rotl64(x, 4) ^ rotl64(x, 9)) + 0x6969F96949A8D5B3U;
    x = (x ^ rotl64(x, 4) ^ rotl64(x, 9));
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->ctr = 0x123456789ABCDEFull;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

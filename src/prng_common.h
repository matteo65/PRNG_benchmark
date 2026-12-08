/*
 * prng_common.h
 *
 * Benchmark a 64-bit PRNG using direct CPU cycle measurements.
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 * 
 * Rotate and other functions used in PRNG
 *
 */
 
#ifndef PRNG_COMMON_H
#define PRNG_COMMON_H

#include <stdint.h> // uintNN_t

#ifdef __cplusplus
extern "C" {
#endif

static inline uint8_t rotl8(uint8_t x, int r)
{
    return (uint8_t) ( (x << r) | (x >> ((-r) & 7)) );
}

static inline uint8_t rotr8(uint8_t x, int r)
{
    return (uint8_t) ( (x << ((-r) & 7)) | (x >> r) );
}

static inline uint16_t rotl16(uint16_t x, int r)
{
    return (uint16_t) ( (x << r) | (x >> ((-r) & 15)) );
}

static inline uint32_t rotl32(uint32_t x, int r)
{
    return (x << r) | (x >> ((-r) & 31));
}

static inline uint32_t rotr32(uint32_t x, int r)
{
    return (x << ((-r) & 31)) | (x >> r);
}

static inline uint64_t rotl64(uint64_t x, int r)
{
    return (x << r) | (x >> ((-r) & 63));
}

static inline uint64_t rotr64(uint64_t x, int r)
{
    return (x << ((-r) & 63)) | (x >> r);
}

static inline uint8_t reverse_bits4(uint8_t x)
{
    x = (uint8_t) ( (x >> 2) | (x << 2) );
    x = (uint8_t) ( ((x & 0xA) >> 1) | ((x & 0x5) << 1) );
    return x;
}

static inline uint8_t reverse_bits8(uint8_t x)
{
    x = (uint8_t) ( (x >> 4) | (x << 4) );
    x = (uint8_t) ( ((x & 0xCC) >> 2) | ((x & 0x33) << 2) );
    x = (uint8_t) ( ((x & 0xAA) >> 1) | ((x & 0x55) << 1) );
    return x;
}

static inline uint32_t reverse_bits32(uint32_t x)
{
    x = (x >> 16) | (x << 16);
    x = ((x & 0xFF00FF00) >> 8) | ((x & 0x00FF00FF) << 8);
    x = ((x & 0xF0F0F0F0) >> 4) | ((x & 0x0F0F0F0F) << 4);
    x = ((x & 0xCCCCCCCC) >> 2) | ((x & 0x33333333) << 2);
    x = ((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1);
    return x;
}

static inline uint64_t reverse_bits64(uint64_t x)
{
    x = (x >> 32) | (x << 32);
    x = ((x & 0xFFFF0000FFFF0000) >> 16) | ((x & 0x0000FFFF0000FFFF) << 16);
    x = ((x & 0xFF00FF00FF00FF00) >> 8)  | ((x & 0x00FF00FF00FF00FF) << 8);
    x = ((x & 0xF0F0F0F0F0F0F0F0) >> 4)  | ((x & 0x0F0F0F0F0F0F0F0F) << 4);
    x = ((x & 0xCCCCCCCCCCCCCCCC) >> 2)  | ((x & 0x3333333333333333) << 2);
    x = ((x & 0xAAAAAAAAAAAAAAAA) >> 1)  | ((x & 0x5555555555555555) << 1);
    return x;
}

static inline uint64_t unsigned_mul128(uint64_t a, uint64_t b, uint64_t *high)
{
	__uint128_t mul = ((__uint128_t) a) * b;
	*high = (uint64_t) (mul >> 64);
	return (uint64_t) mul;
}

static inline uint64_t unsigned_muladd128(uint64_t a, uint64_t b, 
                                          uint64_t c, uint64_t *high)
{
	const __uint128_t t = a * ((__uint128_t) b) + c;
	*high = (uint64_t) (t >> 64);
	return (uint64_t) t;
}

static inline void unsigned_add128(uint64_t *a_hi, uint64_t *a_lo, uint64_t b)
{
	const __uint128_t t = (((__uint128_t)(*a_hi) << 64) | (*a_lo)) + b;
	*a_lo = (uint64_t) t;
	*a_hi = (uint64_t) (t >> 64);
}

static inline void umuladd_128x128p64w(uint64_t a_hi, uint64_t a_lo,
                                       uint64_t *x_hi, uint64_t *x_lo, uint64_t c)
{
	const __uint128_t a = ((__uint128_t) a_hi) << 64 | a_lo;
	const __uint128_t x = ((__uint128_t) (*x_hi)) << 64 | (*x_lo);
	__uint128_t t = a * x + c;
	*x_lo = (uint64_t) t;
	*x_hi = (uint64_t) (t >> 64);
}

static inline uint64_t pcg_bits64(uint64_t *state)
{
    uint64_t word = ((*state >> ((*state >> 59) + 5)) ^ *state) *
        12605985483714917081ull;
    *state = (*state) * 6364136223846793005ull + 1442695040888963407ull;
    return (word >> 43) ^ word;
}

static inline void seed64_to_2x32(uint32_t *s0, uint32_t *s1)
{
    const uint64_t s = 12345678987654321ull;
    *s0 = (uint32_t) s;
    *s1 = (uint32_t) (s >> 32);
}

static inline void seeds_to_array_u32(uint32_t *out, size_t len)
{
    for (size_t i = 0; i < len / 2; i++) {
        uint64_t seed = 0x123456789ABCDEFull + i;
        out[2 * i]      = (uint32_t) seed;
        out[2 * i + 1]  = (uint32_t) (seed >> 32);
    }
    if ((len & 0x1) == 1) {
        out[len - 1] = (uint32_t) 123123123;
    }
}

static inline void seeds_to_array_u64(uint64_t *out, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        out[i] = 0x123456789ABCDEFull + i;
    }
}

static inline void expand_seed64_to_u32(uint32_t *x, size_t len, uint64_t seed)
{
    uint64_t u = seed;
    // Hash the seed using LFSR (xorrot64)
    for (int i = 0; i < 8; i++) {
        u ^= u << 5;
        u ^= rotl64(u, 13) ^ rotl64(u, 47);
    }
    // Expand the seed
    for (size_t i = 0; i < len; i++) {
        u += u * u | 0x40000005;
        const uint64_t y = 6906969069U * (u ^ (u >> 32));
        x[i] = (uint32_t) ((y ^ rotl64(y, 17) ^ rotl64(y, 53)) >> 32);
    }
}

static inline void expand_seed64_to_u64(uint64_t *x, size_t len, uint64_t seed)
{
    uint64_t u = seed;
    // Hash the seed using LFSR (xorrot64)
    for (int i = 0; i < 8; i++) {
        u ^= u << 5;
        u ^= rotl64(u, 13) ^ rotl64(u, 47);
    }
    // Expand the seed
    for (size_t i = 0; i < len; i++) {
        u += u * u | 0x40000005;
        const uint64_t y = 6906969069U * (u ^ (u >> 32));
        x[i] = y ^ rotl64(y, 17) ^ rotl64(y, 53);
    }
}

static inline uint64_t swb_u64(uint64_t x, uint64_t y, uint64_t b_in, uint64_t *b_out)
{
#if defined(HAS_BUILTIN_SUBCLL)
    unsigned long long b_out_buf;
    const uint64_t ans = __builtin_subcll(x, y, b_in, &b_out_buf);
    *b_out = (uint64_t) b_out_buf & 0x1;
    return ans;
#elif defined(__GNUC__) && (__GNUC__ >= 5)
    uint64_t d1, d2;
    const int of1 = __builtin_sub_overflow(x, y, &d1);
    const int of2 = __builtin_sub_overflow(d1, b_in, &d2);
    *b_out = of1 || of2;
    return d2;
#elif defined(_MSC_VER) && defined(_WIN64)
    uint64_t ans;
    *b_out = _subborrow_u64((unsigned char) b_in, x, y, &ans);
    return ans;
#else
    const uint64_t d1 = x - y;
    const uint64_t d2 = d1 - b_in;
    *b_out = (x < y) || (d1 < b_in);
    return d2;
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_COMMON_H */
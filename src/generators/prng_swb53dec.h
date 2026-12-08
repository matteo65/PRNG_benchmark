/**
 * prng_swb53dec.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Subtract-with-borrow generators that work directly with doubles
 * (treated as 53-bit integers).
 *
 *  Generator | Dec.level | TestU01                   | PractRand 0.96
 * -----------|-----------|---------------------------|----------------
 *  13-2-dec  | 3         | SmallCrush/Crush/BigCrush | >= 4 TiB
 *  18-12-dec | 6         |                           |
 *  83-60-dec | 1         | SmallCrush/Crush/BigCrush | 1 TiB
 *  83-60-dec | 2         | SmallCrush/Crush/?        | >= 8 TiB
 *  83-60-dec | 3         | SmallCrush/Crush/?        | >= 4 TiB
 *
 * Dec.level - minimal decimation level to pass the `full` battery
 *
 * Note: 83-60-dec with dec.level 1 fails the BCFN test in PractRand 0.96
 * at 2 TiB sample.
 *
 *    class Swb64:
 *        def __init__(self):
 *            self.r, self.s = 13, 2
 *            self.x = [0] * self.r
 *            self.x[0] = 2**53 - 1
 *            self.c = 1
 *
 *        def next(self):
 *            xj, xi = self.x[self.r - self.s], self.x[0]
 *            d = xj - xi - self.c
 *            xn = d % 2**53
 *            self.c = 1 if d < 0 else 0
 *            self.x = self.x[1:] + [xn]
 *            return xn >> (53 - 32)
 *
 *    swb = Swb64()
 *
 *    for i in range(1_000_000):
 *        swb.next()
 *
 *    for i in range(32):
 *        print(i, hex(swb.x[swb.r - swb.s]), hex(swb.x[0]), hex(swb.c), "|", hex(swb.next()))
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "swb53dec"

//#define SWB_R 83
//#define SWB_S 60
#define SWB_R 13
#define SWB_S 2

#define SWB_DECIM 3
//#define SWB_DECIM 0
#define TWO_M53 0x1.0p-53

typedef struct {    
    double x[SWB_R];
    double c;
    size_t pos;
    int nblocks;
} prng_state_t;

static inline double swb_double(double x, double y, double c_in, double *c_out)
{
    const double delta = x - y - c_in;
    if (delta < 0.0) {
        *c_out = TWO_M53;
        return delta + 1.0;
    } else {
        *c_out = 0.0;
        return delta;
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    for (size_t i = 0; i < SWB_R; i++) {
        obj->x[i] = TWO_M53 * (double) (0x123456789ABCDEFull >> 11);
    } 
    obj->c = (obj->x[0] == 0.0) ? TWO_M53 : 0.0;
    obj->pos = SWB_R;
    obj->nblocks = SWB_DECIM + 1;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == SWB_R) {
        for (int ii = 0; ii < obj->nblocks; ii++) {
            for (int i = 0; i < SWB_S; i++) {
                obj->x[i] = swb_double(obj->x[i + (SWB_R - SWB_S)], obj->x[i], obj->c, &obj->c);
            }
            for (int i = SWB_S; i < SWB_R; i++) {
                obj->x[i] = swb_double(obj->x[i - SWB_S], obj->x[i], obj->c, &obj->c);
            }
            obj->pos = 0;
        }
    }
    return (uint64_t) (0x1.0p32 * obj->x[obj->pos++]);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */

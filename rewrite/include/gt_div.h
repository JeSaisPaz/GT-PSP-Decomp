/* Allegrex integer div/divu semantics (measured on hardware, psptests cpu_div).
 * x86 traps on a zero divisor and on INT_MIN / -1; the PSP defines both results. */
#ifndef GT_DIV_H
#define GT_DIV_H

#include "gt_types.h"

static __inline__ __attribute__((unused)) s32 gt_sdiv(s32 a, s32 b)
{
    if (b == 0)
        return a >= 0 ? -1 : 1;
    if (b == -1)
        return (s32)(0u - (u32)a);
    return a / b;
}

static __inline__ __attribute__((unused)) s32 gt_srem(s32 a, s32 b)
{
    if (b == 0)
        return a;
    if (b == -1)
        return 0;
    return a % b;
}

static __inline__ __attribute__((unused)) u32 gt_udiv(u32 a, u32 b)
{
    if (b == 0)
        return a <= 0xFFFFu ? 0xFFFFu : 0xFFFFFFFFu;
    return a / b;
}

static __inline__ __attribute__((unused)) u32 gt_urem(u32 a, u32 b)
{
    if (b == 0)
        return a;
    return a % b;
}

#endif

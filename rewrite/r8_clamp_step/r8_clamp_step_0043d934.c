/* GT PSP EBOOT 0x0043d934 - two-bound step over the value at *p */
#include "r8_clamp_step.h"

u32 r8_clamp_step_0043d934(const R8ClampLimits *limits, u32 *p)
{
    u32 x = *p;
    u32 result = 0u;
    if (x != 0u) {
        const u32 upper = limits->upper;
        u32 lower = 0u;
        int bounded = 1;
        if (upper != 0u) {
            lower = limits->lower;
        } else if (limits->add_hi != 0u) {
            lower = limits->lower;
        } else {
            bounded = 0;
            result = limits->add_lo + x;
        }
        if (bounded) {
            u32 base;
            if (lower < upper)
                base = x < upper ? limits->add_lo : limits->add_hi;
            else
                base = x < lower ? limits->add_hi : limits->add_lo;
            result = base + x;
        }
    }
    *p = result;
    return result;
}

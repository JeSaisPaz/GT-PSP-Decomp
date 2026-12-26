/* GT PSP EBOOT 0x001898a0 - add the delta to the remaining count when active and nonzero. */
#include "c2r3_small2.h"

u32 r3s2_001898a0_increase(R3TimerObject *obj, s32 delta)
{
    u32 result = 0;
    s32 old;
    s32 remaining;

    if (obj->active_4c0 != 0) {
        old = obj->remaining_4bc;
        remaining = old - delta;
        if (old > 0) {
            obj->remaining_4bc = remaining;
            result = 1;
            if (remaining < 1) {
                obj->active_4c0 = 0;
                obj->remaining_4bc = 0;
            }
        }
    }
    return result;
}

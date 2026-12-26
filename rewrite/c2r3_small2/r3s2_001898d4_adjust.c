/* GT PSP EBOOT 0x001898d4 - adjust the timer by the signed delta: decrease when negative, increase otherwise. */
#include "c2r3_small2.h"

u32 r3s2_001898d4_adjust(R3TimerObject *obj, s32 delta)
{
    if (delta == 0)
        return 0;
    if (delta < 0)
        return r3_small2_decrease_00189854(obj, -delta);
    return r3_small2_increase_001898a0(obj, delta);
}

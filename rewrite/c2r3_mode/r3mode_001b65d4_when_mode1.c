/* GT PSP EBOOT 0x001b65d4 - when the low two mode bits equal one, forward to the mode handler. */
#include "c2r3_mode.h"
void r3mode_001b65d4_when_mode1(R3ModeObj *obj)
{
    u32 mode = obj->mode_bits_60 & 3u;
    if (mode != 1u)
        return;
    fn_0027405c(obj);
    return;
}

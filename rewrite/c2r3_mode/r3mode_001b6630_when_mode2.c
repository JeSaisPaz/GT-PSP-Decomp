/* GT PSP EBOOT 0x001b6630 - when the low two mode bits equal two, forward to the mode handler. */
#include "c2r3_mode.h"
void r3mode_001b6630_when_mode2(R3ModeObj *obj)
{
    u32 mode = obj->mode_bits_60 & 3u;
    if (mode != 2u)
        return;
    fn_0027405c(obj);
    return;
}

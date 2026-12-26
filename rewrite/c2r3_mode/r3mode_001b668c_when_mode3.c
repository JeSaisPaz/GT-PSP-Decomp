/* GT PSP EBOOT 0x001b668c - when the low two mode bits equal three, forward to the mode handler. */
#include "c2r3_mode.h"
void r3mode_001b668c_when_mode3(R3ModeObj *obj)
{
    u32 mode = obj->mode_bits_60 & 3u;
    if (mode != 3u)
        return;
    fn_0027405c(obj);
    return;
}

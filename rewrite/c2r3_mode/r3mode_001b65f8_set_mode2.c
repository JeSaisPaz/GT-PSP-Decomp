/* GT PSP EBOOT 0x001b65f8 - install mode two when the mode guard allows it. */
#include "c2r3_mode.h"
u32 r3mode_001b65f8_set_mode2(R3ModeObj *obj)
{
    u32 result = fn_00272e88(obj);
    if (result == 0u) {
        result = (obj->mode_bits_60 & ~3u) | 2u;
        obj->mode_bits_60 = result;
    }
    return result;
}

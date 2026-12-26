/* GT PSP EBOOT 0x001b6654 - install mode three when the mode guard allows it. */
#include "c2r3_mode.h"
u32 r3mode_001b6654_set_mode3(R3ModeObj *obj)
{
    u32 result = fn_00272e88(obj);
    if (result == 0u) {
        result = (obj->mode_bits_60 & ~3u) | 3u;
        obj->mode_bits_60 = result;
    }
    return result;
}

/* GT PSP EBOOT 0x0019c120 - enter the sound state, marking the flag bit and returning 2 when bit 3 was set. */
#include "c2r3_small2.h"

u32 r3s2_0019c120_enter_sound(R3SoundOwner *obj, u32 argument)
{
    u32 result = 0;
    if ((obj->flags_13c & 8u) != 0) {
        obj->flags_13c = obj->flags_13c | 0x10u;
        r3_small2_sound_0019bd68(obj, argument);
        result = 2;
    }
    return result;
}

/* GT PSP EBOOT 0x0019bcc8 - enter the sound state unless bit 3 of the flag word is set. */
#include "c2r3_small1.h"

void r3sm_0019bcc8_enter_sound(R3SoundFlagsObj *obj, u32 value2)
{
    if ((obj->flags_13c & 8u) == 0)
        r3_small_sound_0019bab0(obj, value2);
}

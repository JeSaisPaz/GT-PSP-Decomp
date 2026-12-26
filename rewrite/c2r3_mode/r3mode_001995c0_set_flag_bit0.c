/* GT PSP EBOOT 0x001995c0 - set flag bit zero from the low input bit. */
#include "c2r3_mode.h"
u32 r3mode_001995c0_set_flag_bit0(R3FlagWordObj *obj, u32 bit)
{
    u32 value = (obj->flags_13c & ~1u) | (bit & 1u);
    obj->flags_13c = value;
    return value;
}

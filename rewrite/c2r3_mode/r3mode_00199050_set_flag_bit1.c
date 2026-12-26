/* GT PSP EBOOT 0x00199050 - set flag bit one from the low input bit. */
#include "c2r3_mode.h"
u32 r3mode_00199050_set_flag_bit1(R3FlagWordObj *obj, u32 bit)
{
    u32 value = (obj->flags_13c & ~(1u << 1)) | ((bit & 1u) << 1);
    obj->flags_13c = value;
    return value;
}

/* GT PSP EBOOT 0x0019914c - store input at +0x130/+0x128 and set flag bit 0x40. */
#include "c2r3_ops.h"
u32 r3ops_0019914c_store_130_flags(R3RangeObj *obj, float input)
{
    u32 flags = obj->flags_13c;
    obj->mirror_130 = input;
    flags |= 0x40u;
    obj->flags_13c = flags;
    obj->lower_limit_128 = input;
    return flags;
}

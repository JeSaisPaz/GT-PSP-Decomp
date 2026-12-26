/* GT PSP EBOOT 0x001990b0 - store input at +0x12c/+0x124 and set flag bit 0x40. */
#include "c2r3_ops.h"
u32 r3ops_001990b0_store_12c_flags(R3RangeObj *obj, float input)
{
    u32 flags = obj->flags_13c;
    obj->mirror_12c = input;
    flags |= 0x40u;
    obj->flags_13c = flags;
    obj->upper_limit_124 = input;
    return flags;
}

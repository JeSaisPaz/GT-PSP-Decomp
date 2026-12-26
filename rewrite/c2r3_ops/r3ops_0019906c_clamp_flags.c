/* GT PSP EBOOT 0x0019906c - clamp input into stored range and set the two clamp flag bits. */
#include "c2r3_ops.h"
u32 r3ops_0019906c_clamp_flags(R3RangeObj *obj, float input)
{
    float upper = obj->upper_limit_124;
    if (!(input < upper))
        upper = input;
    float value = obj->lower_limit_128;
    if (!(value < upper))
        value = upper;
    obj->clamped_120 = value;
    u32 flags = obj->flags_13c | 0x60u;
    obj->flags_13c = flags;
    return flags;
}

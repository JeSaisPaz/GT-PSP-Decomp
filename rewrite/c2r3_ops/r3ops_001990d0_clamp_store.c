/* GT PSP EBOOT 0x001990d0 - clamp input into range and store the result at +0x148. */
#include "c2r3_ops.h"
float r3ops_001990d0_clamp_store(R3RangeObj *obj, float input)
{
    float upper = obj->upper_limit_124;
    if (!(input < upper))
        upper = input;
    float value = obj->lower_limit_128;
    if (!(value < upper))
        value = upper;
    obj->result_148 = value;
    return value;
}

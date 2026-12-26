/* GT PSP EBOOT 0x000cebc8 - clamp/scale an angle against a context when available */
#include "r2_tail_ops.h"
float r2_tail_000cebc8_op(float value, u32 *context)
{
    u32 state;
    if (r2_ext_000d75c4(gt_ptr_from_u32(*context)) == 0)
        return value;
    state = r2_ext_000d75c4(gt_ptr_from_u32(*context));
    return r2_ext_000f70c8(value, state);
}

/* GT PSP EBOOT 0x000c0e68 - pair of interpolated values from a handle */
#include "r2_tail_ops.h"
float r2_tail_000c0e68_op(float value, R2TailHandle *handle, u32 arg, float *out)
{
    float pair[2];
    r2_ext_000f6c80(pair, gt_ptr_from_u32(handle->state_10), gt_ptr_from_u32(arg), value);
    if (out != 0)
        *out = pair[0];
    return pair[1];
}

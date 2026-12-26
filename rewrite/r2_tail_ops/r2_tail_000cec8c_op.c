/* GT PSP EBOOT 0x000cec8c - sample a context value and clamp negative output to zero */
#include "r2_tail_ops.h"
float r2_tail_000cec8c_op(float value, u32 *holder, u32 mode)
{
    float pair[2];
    if (r2_ext_000d75c4(gt_ptr_from_u32(*holder)) != 0) {
        u32 state = r2_ext_000d75c4(gt_ptr_from_u32(*holder));
        r2_ext_000f6c80(pair, gt_ptr_from_u32(state), gt_ptr_from_u32(mode), value);
        if (pair[1] < 0.0f)
            return 0.0f;
        return pair[1];
    }
    return 0.0f;
}

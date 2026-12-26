/* GT PSP EBOOT 0x000c96d8 - update four wheel/contact samples from an object */
#include "r2_tail_ops.h"
void r2_tail_000c96d8_op(u32 unused, R2TailWheelInput *input, u32 mode)
{
    s32 i;
    (void)unused;
    for (i = 0; i < 4; i++) {
        u32 object = r2_ext_000c7360((u32)i);
        r2_ext_000c962c(object, mode, input->angle_20);
    }
}

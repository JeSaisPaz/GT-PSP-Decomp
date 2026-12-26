/* GT PSP EBOOT 0x003e136c - true tail call to 0x001b4edc. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e136c(GenTailObj_003e136c *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003e136c_001b4edc(gt_u32_from_ptr(((u8 *) value) + 0x64), value2, value3);
}

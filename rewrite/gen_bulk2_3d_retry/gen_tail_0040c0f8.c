/* GT PSP EBOOT 0x0040c0f8 - true tail call to 0x00206de8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c0f8(GenTailObj_0040c0f8 *value)
{
    (void)value;
    return gt_fpu_bits(gen_tailcallee_0040c0f8_00206de8(((void *)value + 32)));
}

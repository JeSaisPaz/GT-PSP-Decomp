/* GT PSP EBOOT 0x0040c108 - true tail call to 0x00206e10. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c108(GenTailObj_0040c108 *value)
{
    (void)value;
    return gt_fpu_bits(gen_tailcallee_0040c108_00206e10(((void *)value + 32)));
}

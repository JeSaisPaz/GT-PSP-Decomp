/* GT PSP EBOOT 0x0040c118 - true tail call to 0x00206e38. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c118(GenTailObj_0040c118 *value)
{
    (void)value;
    return gt_fpu_bits(gen_tailcallee_0040c118_00206e38(((void *)value + 32)));
}

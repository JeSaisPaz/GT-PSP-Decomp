/* GT PSP EBOOT 0x0040c120 - true tail call to 0x00206f60. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c120(GenTailObj_0040c120 *value, float value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0040c120_00206f60(((void *)value + 32), value2);
}

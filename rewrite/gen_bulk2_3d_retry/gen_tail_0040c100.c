/* GT PSP EBOOT 0x0040c100 - true tail call to 0x00207000. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c100(GenTailObj_0040c100 *value, float value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0040c100_00207000(((void *)value + 32), value2);
}

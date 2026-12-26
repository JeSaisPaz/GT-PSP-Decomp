/* GT PSP EBOOT 0x0040eaf0 - true tail call to 0x00204a38. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040eaf0(void *value)
{
    (void)value;
    return gen_tailcallee_0040eaf0_00204a38(((void *)value + -56));
}

/* GT PSP EBOOT 0x00410a34 - true tail call to 0x0020c268. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00410a34(void *value)
{
    (void)value;
    return gen_tailcallee_00410a34_0020c268(((void *)value + -56));
}

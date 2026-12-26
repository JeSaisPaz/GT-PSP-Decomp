/* GT PSP EBOOT 0x00410a3c - true tail call to 0x0020c2d8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00410a3c(void *value)
{
    (void)value;
    return gen_tailcallee_00410a3c_0020c2d8(((void *)value + -56));
}

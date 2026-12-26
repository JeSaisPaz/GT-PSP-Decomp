/* GT PSP EBOOT 0x00400f5c - true tail call to 0x001d4cb0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00400f5c(void *value)
{
    (void)value;
    return gen_tailcallee_00400f5c_001d4cb0(((void *)value + -56));
}

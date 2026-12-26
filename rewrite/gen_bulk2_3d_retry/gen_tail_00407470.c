/* GT PSP EBOOT 0x00407470 - true tail call to 0x001f0140. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00407470(void *value)
{
    (void)value;
    return gen_tailcallee_00407470_001f0140(((void *)value + -56));
}

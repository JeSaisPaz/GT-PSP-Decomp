/* GT PSP EBOOT 0x004030f4 - true tail call to 0x001d7ce8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_004030f4(void *value)
{
    (void)value;
    return gen_tailcallee_004030f4_001d7ce8(((void *)value + -56));
}

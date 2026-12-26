/* GT PSP EBOOT 0x003f9ec4 - true tail call to 0x001b1694. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f9ec4(void *value)
{
    (void)value;
    return gen_tailcallee_003f9ec4_001b1694(((void *)value + -56));
}

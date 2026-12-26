/* GT PSP EBOOT 0x003ef37c - true tail call to 0x001964e0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ef37c(void *value)
{
    (void)value;
    return gen_tailcallee_003ef37c_001964e0(((void *)value + -56));
}

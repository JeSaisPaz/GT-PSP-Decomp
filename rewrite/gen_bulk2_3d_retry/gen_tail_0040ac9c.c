/* GT PSP EBOOT 0x0040ac9c - true tail call to 0x001f876c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040ac9c(void *value)
{
    (void)value;
    return gen_tailcallee_0040ac9c_001f876c(((void *)value + -56));
}

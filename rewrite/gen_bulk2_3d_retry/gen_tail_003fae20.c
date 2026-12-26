/* GT PSP EBOOT 0x003fae20 - true tail call to 0x001b7b3c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fae20(void *value)
{
    (void)value;
    return gen_tailcallee_003fae20_001b7b3c(((void *)value + -56));
}

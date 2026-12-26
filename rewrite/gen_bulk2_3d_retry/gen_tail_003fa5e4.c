/* GT PSP EBOOT 0x003fa5e4 - true tail call to 0x001b594c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fa5e4(void *value)
{
    (void)value;
    return gen_tailcallee_003fa5e4_001b594c(((void *)value + -56));
}

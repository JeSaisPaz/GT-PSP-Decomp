/* GT PSP EBOOT 0x003fa1d0 - true tail call to 0x001b3178. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fa1d0(void *value)
{
    (void)value;
    return gen_tailcallee_003fa1d0_001b3178(((void *)value + -56));
}

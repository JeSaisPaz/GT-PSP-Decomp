/* GT PSP EBOOT 0x003fa1d8 - true tail call to 0x001b31cc. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fa1d8(void *value)
{
    (void)value;
    return gen_tailcallee_003fa1d8_001b31cc(((void *)value + -56));
}

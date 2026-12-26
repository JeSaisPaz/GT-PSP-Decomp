/* GT PSP EBOOT 0x003fa5ec - true tail call to 0x001b5990. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fa5ec(void *value)
{
    (void)value;
    return gen_tailcallee_003fa5ec_001b5990(((void *)value + -56));
}

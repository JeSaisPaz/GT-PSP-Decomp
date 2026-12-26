/* GT PSP EBOOT 0x003f03a0 - true tail call to 0x0019a2a8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f03a0(void *value)
{
    (void)value;
    return gen_tailcallee_003f03a0_0019a2a8(((void *)value + -56));
}

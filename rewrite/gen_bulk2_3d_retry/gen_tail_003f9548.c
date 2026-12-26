/* GT PSP EBOOT 0x003f9548 - true tail call to 0x001b0dd8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f9548(void *value)
{
    (void)value;
    return gen_tailcallee_003f9548_001b0dd8(((void *)value + -56));
}

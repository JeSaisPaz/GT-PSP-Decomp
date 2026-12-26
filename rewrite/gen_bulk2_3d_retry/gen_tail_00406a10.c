/* GT PSP EBOOT 0x00406a10 - true tail call to 0x001e9894. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00406a10(void *value)
{
    (void)value;
    return gen_tailcallee_00406a10_001e9894(((void *)value + -56));
}

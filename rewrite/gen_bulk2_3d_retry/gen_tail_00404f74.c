/* GT PSP EBOOT 0x00404f74 - true tail call to 0x001de660. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00404f74(void *value)
{
    (void)value;
    return gen_tailcallee_00404f74_001de660(((void *)value + -56));
}

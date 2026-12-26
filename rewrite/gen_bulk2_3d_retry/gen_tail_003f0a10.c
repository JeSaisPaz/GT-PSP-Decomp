/* GT PSP EBOOT 0x003f0a10 - true tail call to 0x0019d214. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f0a10(void *value)
{
    (void)value;
    return gen_tailcallee_003f0a10_0019d214(((void *)value + -56));
}

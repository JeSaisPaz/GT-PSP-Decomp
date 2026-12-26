/* GT PSP EBOOT 0x003f0a08 - true tail call to 0x0019d180. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f0a08(void *value)
{
    (void)value;
    return gen_tailcallee_003f0a08_0019d180(((void *)value + -56));
}

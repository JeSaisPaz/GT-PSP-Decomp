/* GT PSP EBOOT 0x003f3a38 - true tail call to 0x001a1ab0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f3a38(void *value)
{
    (void)value;
    return gen_tailcallee_003f3a38_001a1ab0(((void *)value + -56));
}

/* GT PSP EBOOT 0x003f198c - true tail call to 0x0019ea00. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f198c(void *value)
{
    (void)value;
    return gen_tailcallee_003f198c_0019ea00(((void *)value + -56));
}

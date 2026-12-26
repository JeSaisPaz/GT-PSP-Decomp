/* GT PSP EBOOT 0x003ec940 - true tail call to 0x0018e18c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec940(void *value)
{
    (void)value;
    return gen_tailcallee_003ec940_0018e18c(((void *)value + -56));
}

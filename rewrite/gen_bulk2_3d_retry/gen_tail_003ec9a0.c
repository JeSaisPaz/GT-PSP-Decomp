/* GT PSP EBOOT 0x003ec9a0 - true tail call to 0x0018ff1c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec9a0(void *value)
{
    (void)value;
    return gen_tailcallee_003ec9a0_0018ff1c(((void *)value + -56));
}

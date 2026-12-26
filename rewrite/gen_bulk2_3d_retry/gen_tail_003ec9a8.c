/* GT PSP EBOOT 0x003ec9a8 - true tail call to 0x0018ff6c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ec9a8(void *value)
{
    (void)value;
    return gen_tailcallee_003ec9a8_0018ff6c(((void *)value + -56));
}

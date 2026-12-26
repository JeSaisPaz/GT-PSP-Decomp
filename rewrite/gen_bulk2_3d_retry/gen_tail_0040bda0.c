/* GT PSP EBOOT 0x0040bda0 - true tail call to 0x001fe84c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040bda0(void *value)
{
    (void)value;
    return gen_tailcallee_0040bda0_001fe84c(((void *)value + -56));
}

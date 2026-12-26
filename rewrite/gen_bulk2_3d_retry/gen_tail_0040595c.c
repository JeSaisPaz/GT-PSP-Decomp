/* GT PSP EBOOT 0x0040595c - true tail call to 0x001e29f4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040595c(void *value)
{
    (void)value;
    return gen_tailcallee_0040595c_001e29f4(((void *)value + -56));
}

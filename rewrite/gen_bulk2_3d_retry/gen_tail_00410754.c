/* GT PSP EBOOT 0x00410754 - true tail call to 0x00209d5c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00410754(void *value)
{
    (void)value;
    return gen_tailcallee_00410754_00209d5c(((void *)value + -56));
}

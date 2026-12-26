/* GT PSP EBOOT 0x0040cc88 - true tail call to 0x00201884. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040cc88(void *value)
{
    (void)value;
    return gen_tailcallee_0040cc88_00201884(((void *)value + -56));
}

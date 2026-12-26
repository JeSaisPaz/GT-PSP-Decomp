/* GT PSP EBOOT 0x0040cc80 - true tail call to 0x002017f0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040cc80(void *value)
{
    (void)value;
    return gen_tailcallee_0040cc80_002017f0(((void *)value + -56));
}

/* GT PSP EBOOT 0x003f03a8 - true tail call to 0x0019a304. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f03a8(void *value)
{
    (void)value;
    return gen_tailcallee_003f03a8_0019a304(((void *)value + -56));
}

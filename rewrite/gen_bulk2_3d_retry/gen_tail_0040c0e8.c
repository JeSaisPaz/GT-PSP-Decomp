/* GT PSP EBOOT 0x0040c0e8 - true tail call to 0x001ff928. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040c0e8(void *value)
{
    (void)value;
    return gen_tailcallee_0040c0e8_001ff928(((void *)value + -56));
}

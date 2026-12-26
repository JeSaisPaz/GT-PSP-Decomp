/* GT PSP EBOOT 0x0040bda8 - true tail call to 0x001fe8f4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040bda8(void *value)
{
    (void)value;
    return gen_tailcallee_0040bda8_001fe8f4(((void *)value + -56));
}

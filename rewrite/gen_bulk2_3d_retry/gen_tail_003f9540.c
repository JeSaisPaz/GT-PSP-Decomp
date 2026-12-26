/* GT PSP EBOOT 0x003f9540 - true tail call to 0x001b0d94. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f9540(void *value)
{
    (void)value;
    return gen_tailcallee_003f9540_001b0d94(((void *)value + -56));
}

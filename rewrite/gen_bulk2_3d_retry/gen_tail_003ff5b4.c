/* GT PSP EBOOT 0x003ff5b4 - true tail call to 0x001cc4f4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003ff5b4(void *value)
{
    (void)value;
    return gen_tailcallee_003ff5b4_001cc4f4(((void *)value + -56));
}

/* GT PSP EBOOT 0x00407360 - true tail call to 0x001eb8a8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00407360(void *value)
{
    (void)value;
    return gen_tailcallee_00407360_001eb8a8(((void *)value + -56));
}

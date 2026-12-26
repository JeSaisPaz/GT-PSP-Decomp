/* GT PSP EBOOT 0x00407368 - true tail call to 0x001eb980. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_00407368(void *value)
{
    (void)value;
    return gen_tailcallee_00407368_001eb980(((void *)value + -56));
}

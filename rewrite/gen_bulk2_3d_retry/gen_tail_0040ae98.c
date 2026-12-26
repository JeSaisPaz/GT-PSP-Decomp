/* GT PSP EBOOT 0x0040ae98 - true tail call to 0x001fa9ac. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_0040ae98(void *value)
{
    (void)value;
    return gen_tailcallee_0040ae98_001fa9ac(((void *)value + -56));
}

/* GT PSP EBOOT 0x003f3a30 - true tail call to 0x001a1868. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f3a30(void *value)
{
    (void)value;
    return gen_tailcallee_003f3a30_001a1868(((void *)value + -56));
}

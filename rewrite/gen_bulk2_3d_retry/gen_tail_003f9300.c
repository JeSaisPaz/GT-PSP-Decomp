/* GT PSP EBOOT 0x003f9300 - true tail call to 0x001afed8. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f9300(void *value)
{
    (void)value;
    return gen_tailcallee_003f9300_001afed8(((void *)value + -56));
}

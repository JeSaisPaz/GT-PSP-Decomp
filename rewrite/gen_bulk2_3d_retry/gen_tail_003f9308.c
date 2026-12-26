/* GT PSP EBOOT 0x003f9308 - true tail call to 0x001aff78. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003f9308(void *value)
{
    (void)value;
    return gen_tailcallee_003f9308_001aff78(((void *)value + -56));
}

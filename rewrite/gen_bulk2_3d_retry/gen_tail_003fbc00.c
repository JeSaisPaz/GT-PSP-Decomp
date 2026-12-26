/* GT PSP EBOOT 0x003fbc00 - true tail call to 0x001bbda0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fbc00(void *value)
{
    (void)value;
    return gen_tailcallee_003fbc00_001bbda0(((void *)value + -56));
}

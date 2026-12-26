/* GT PSP EBOOT 0x003fae28 - true tail call to 0x001b7bb0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003fae28(void *value)
{
    (void)value;
    return gen_tailcallee_003fae28_001b7bb0(((void *)value + -56));
}

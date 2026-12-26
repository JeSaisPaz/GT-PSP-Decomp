/* GT PSP EBOOT 0x003b95c0 - true tail call to 0x003b95d0. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003b95c0(void *value)
{
    (void)value;
    return gen_tailcallee_003b95c0_003b95d0(((void *)value + -12));
}

/* GT PSP EBOOT 0x003b40a0 - true tail call to 0x003b40a8. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003b40a0(void *value)
{
    (void)value;
    return gen_tailcallee_003b40a0_003b40a8(((void *)value + -4));
}

/* GT PSP EBOOT 0x003b9590 - true tail call to 0x003b9598. */
#include "gen_bulk2_38_retry.h"

void gen_tail_003b9590(void *value)
{
    (void)value;
    gen_tailcallee_003b9590_003b9598(((void *)value + -8));
    return;
}

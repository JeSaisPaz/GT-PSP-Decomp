/* GT PSP EBOOT 0x003b411c - true tail call to 0x003b4124. */
#include "gen_bulk2_38_retry.h"

void gen_tail_003b411c(void *value)
{
    (void)value;
    gen_tailcallee_003b411c_003b4124(((void *)value + -4));
    return;
}

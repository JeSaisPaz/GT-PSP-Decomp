/* GT PSP EBOOT 0x003b40ec - true tail call to 0x000c0f3c. */
#include "gen_bulk2_38_retry.h"

u32 gen_tail_003b40ec(GenTailObj_003b40ec *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_003b40ec_000c0f3c(((void *)value + -8), value2);
}

/* GT PSP EBOOT 0x003e0e1c - true tail call to 0x001b4c18. */
#include "gen_bulk2_3d_retry.h"

void gen_tail_003e0e1c(GenTailObj_003e0e1c *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003e0e1c_001b4c18(((void *)value + 120), value2);
    return;
}

/* GT PSP EBOOT 0x00383e9c - true tail call to 0x001b4da0. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383e9c(GenTailObj_00383e9c *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_00383e9c_001b4da0(((void *)value + 132), value2, value3, value4);
}

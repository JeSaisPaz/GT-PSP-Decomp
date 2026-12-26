/* GT PSP EBOOT 0x00383f88 - true tail call to 0x001b4da0. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383f88(GenTailObj_00383f88 *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_00383f88_001b4da0(((void *)value + 232), value2, value3, value4);
}

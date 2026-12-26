/* GT PSP EBOOT 0x00383ea4 - true tail call to 0x001b4bb4. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383ea4(GenTailObj_00383ea4 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_00383ea4_001b4bb4(((void *)value + 132), value2, value3);
}

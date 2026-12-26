/* GT PSP EBOOT 0x00383fa0 - true tail call to 0x001b4e5c. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383fa0(GenTailObj_00383fa0 *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_00383fa0_001b4e5c(((void *)value + 232), value2, value3, value4);
}

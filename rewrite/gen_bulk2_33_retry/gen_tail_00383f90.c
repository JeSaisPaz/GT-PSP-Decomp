/* GT PSP EBOOT 0x00383f90 - true tail call to 0x001b4bb4. */
#include "gen_bulk2_33_retry.h"

u32 gen_tail_00383f90(GenTailObj_00383f90 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_00383f90_001b4bb4(((void *)value + 232), value2, value3);
}

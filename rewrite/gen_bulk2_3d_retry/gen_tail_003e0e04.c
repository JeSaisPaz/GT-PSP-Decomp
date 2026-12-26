/* GT PSP EBOOT 0x003e0e04 - true tail call to 0x001b4bb4. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e0e04(GenTailObj_003e0e04 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_003e0e04_001b4bb4(((void *)value + 120), value2, value3);
}

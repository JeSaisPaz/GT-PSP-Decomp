/* GT PSP EBOOT 0x003e0dfc - true tail call to 0x001b4da0. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e0dfc(GenTailObj_003e0dfc *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_003e0dfc_001b4da0(((void *)value + 120), value2, value3, value4);
}

/* GT PSP EBOOT 0x003e1374 - true tail call to 0x001b4e5c. */
#include "gen_bulk2_3d_retry.h"

u32 gen_tail_003e1374(GenTailObj_003e1374 *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_003e1374_001b4e5c(((void *)value + 100), value2, value3, value4);
}

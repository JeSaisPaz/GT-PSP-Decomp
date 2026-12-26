/* GT PSP EBOOT 0x001b4edc - true tail call to 0x001b4da0. */
#include "p2_b06_00.h"

u32 gen_tail_001b4edc(u32 value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_001b4edc_001b4da0(value, value2, value3, 0u);
}

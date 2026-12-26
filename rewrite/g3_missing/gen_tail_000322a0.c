/* GT PSP EBOOT 0x000322a0 - true tail call to 0x00032124. */
#include "g3_missing.h"

u32 gen_tail_000322a0(void *value, u32 value2, u32 value3, u32 value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    return gen_tailcallee_000322a0_00032124(value, value2, value3, value4, gen_arru8_004edb84);
}

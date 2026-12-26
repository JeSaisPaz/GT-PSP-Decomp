/* GT PSP EBOOT 0x00033114 - true tail call to 0x00032fd4. */
#include "g3_missing.h"

void gen_tail_00033114(void *value, u32 value2, u32 value3, void *value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    gen_tailcallee_00033114_00032fd4(value, value2, value3, value4, gen_arru8_004edb30);
}

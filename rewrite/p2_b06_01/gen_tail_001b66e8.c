/* GT PSP EBOOT 0x001b66e8 - true tail call to 0x0027ad20. */
#include "p2_b06_01.h"

void gen_tail_001b66e8(u32 value, void *value2, u32 value3, void *value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    gen_tailcallee_001b66e8_0027ad20(value, value2, value3, value4);
    return;
}

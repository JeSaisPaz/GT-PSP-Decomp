/* GT PSP EBOOT 0x0009f980 - true tail call to 0x000a3c6c. */
#include "gen_front_08.h"

void gen_tail_0009f980(GenTailObj_0009f980 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_0009f980_000a3c6c(((void *)value + 792), value2, value3);
    return;
}

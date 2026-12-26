/* GT PSP EBOOT 0x003a0d20 - true tail call to 0x0007d3a8. */
#include "g3_missing.h"

void gen_tail_003a0d20(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003a0d20_0007d3a8(value, value2);
    return;
}

/* GT PSP EBOOT 0x0038faa0 - true tail call to 0x00067d50. */
#include "g3_missing.h"

void gen_tail_0038faa0(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0038faa0_00067d50(value, value2);
    return;
}

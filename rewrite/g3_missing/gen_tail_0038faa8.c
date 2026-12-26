/* GT PSP EBOOT 0x0038faa8 - true tail call to 0x00067a50. */
#include "g3_missing.h"

void gen_tail_0038faa8(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0038faa8_00067a50(value, value2);
    return;
}

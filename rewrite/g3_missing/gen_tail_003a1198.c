/* GT PSP EBOOT 0x003a1198 - true tail call to 0x0007df18. */
#include "g3_missing.h"

void gen_tail_003a1198(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003a1198_0007df18(value, value2);
    return;
}

/* GT PSP EBOOT 0x00392e54 - true tail call to 0x0006ee18. */
#include "g3_missing.h"

void gen_tail_00392e54(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00392e54_0006ee18(value, value2);
    return;
}

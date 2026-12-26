/* GT PSP EBOOT 0x00392774 - true tail call to 0x0006da7c. */
#include "g3_missing.h"

void gen_tail_00392774(u32 value, void *value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00392774_0006da7c(value, value2);
    return;
}

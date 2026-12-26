/* GT PSP EBOOT 0x00393450 - true tail call to 0x0006f8fc. */
#include "g3_missing.h"

void gen_tail_00393450(u32 value)
{
    (void)value;
    gen_tailcallee_00393450_0006f8fc(value);
    return;
}

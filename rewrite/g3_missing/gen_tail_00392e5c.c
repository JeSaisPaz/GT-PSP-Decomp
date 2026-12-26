/* GT PSP EBOOT 0x00392e5c - true tail call to 0x0006e470. */
#include "g3_missing.h"

void gen_tail_00392e5c(u32 value)
{
    (void)value;
    gen_tailcallee_00392e5c_0006e470(value);
    return;
}

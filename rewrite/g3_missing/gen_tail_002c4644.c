/* GT PSP EBOOT 0x002c4644 - true tail call to 0x00331254. */
#include "g3_missing.h"

void gen_tail_002c4644(u32 value)
{
    (void)value;
    gen_tailcallee_002c4644_00331254(value);
    return;
}

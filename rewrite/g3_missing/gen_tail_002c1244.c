/* GT PSP EBOOT 0x002c1244 - true tail call to 0x002c10dc. */
#include "g3_missing.h"

void gen_tail_002c1244(u32 value)
{
    (void)value;
    gen_tailcallee_002c1244_002c10dc(value);
    return;
}

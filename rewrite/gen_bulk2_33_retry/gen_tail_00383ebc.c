/* GT PSP EBOOT 0x00383ebc - true tail call to 0x001b4c18. */
#include "gen_bulk2_33_retry.h"

void gen_tail_00383ebc(GenTailObj_00383ebc *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00383ebc_001b4c18(((void *)value + 132), value2);
    return;
}

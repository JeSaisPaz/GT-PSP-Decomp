/* GT PSP EBOOT 0x00383fa8 - true tail call to 0x001b4c18. */
#include "gen_bulk2_33_retry.h"

void gen_tail_00383fa8(GenTailObj_00383fa8 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00383fa8_001b4c18(((void *)value + 232), value2);
    return;
}

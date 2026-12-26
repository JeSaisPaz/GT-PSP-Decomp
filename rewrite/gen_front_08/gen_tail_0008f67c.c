/* GT PSP EBOOT 0x0008f67c - true tail call to 0x0008f258. */
#include "gen_front_08.h"

void gen_tail_0008f67c(GenTailObj_0008f67c *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0008f67c_0008f258(value->f_0, value2);
    return;
}

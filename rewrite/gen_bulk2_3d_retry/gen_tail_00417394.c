/* GT PSP EBOOT 0x00417394 - true tail call to 0x00360654. */
#include "gen_bulk2_3d_retry.h"

void gen_tail_00417394(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00417394_00360654(value2);
    return;
}

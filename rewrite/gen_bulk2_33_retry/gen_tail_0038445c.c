/* GT PSP EBOOT 0x0038445c - true tail call to 0x00360654. */
#include "gen_bulk2_33_retry.h"

void gen_tail_0038445c(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0038445c_00360654(value2);
    return;
}

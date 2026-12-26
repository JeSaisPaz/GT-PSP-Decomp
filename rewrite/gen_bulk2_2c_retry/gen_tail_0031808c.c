/* GT PSP EBOOT 0x0031808c - true tail call to 0x0031803c. */
#include "gen_bulk2_2c_retry.h"

void gen_tail_0031808c(u32 value)
{
    (void)value;
    gen_tailcallee_0031808c_0031803c(value, 4294967295u);
    return;
}

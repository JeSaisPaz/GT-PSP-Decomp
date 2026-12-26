/* GT PSP EBOOT 0x0005a18c - true tail call to 0x00106e5c. */
#include "gen_front_04.h"

void gen_tail_0005a18c(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0005a18c_00106e5c(value2);
    return;
}

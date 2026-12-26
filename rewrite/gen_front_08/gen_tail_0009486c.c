/* GT PSP EBOOT 0x0009486c - true tail call to 0x000f527c. */
#include "gen_front_08.h"

void gen_tail_0009486c(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0009486c_000f527c(value, value2);
    return;
}

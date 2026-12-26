/* GT PSP EBOOT 0x00072b7c - true tail call to 0x000722f8. */
#include "gen_front_06.h"

void gen_tail_00072b7c(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00072b7c_000722f8(value, value2, 0u);
    return;
}

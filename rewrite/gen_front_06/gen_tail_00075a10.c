/* GT PSP EBOOT 0x00075a10 - true tail call to 0x00075990. */
#include "gen_front_06.h"

void gen_tail_00075a10(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00075a10_00075990(value, value2);
    return;
}

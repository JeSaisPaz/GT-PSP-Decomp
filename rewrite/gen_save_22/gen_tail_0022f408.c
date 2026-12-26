/* GT PSP EBOOT 0x0022f408 - true tail call to 0x0022f330. */
#include "gen_save_22.h"

void gen_tail_0022f408(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0022f408_0022f330(value, value2);
    return;
}

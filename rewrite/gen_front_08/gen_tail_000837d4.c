/* GT PSP EBOOT 0x000837d4 - true tail call to 0x00083678. */
#include "gen_front_08.h"

void gen_tail_000837d4(void *value, u32 value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    gen_tailcallee_000837d4_00083678(value, value2, value3);
    return;
}

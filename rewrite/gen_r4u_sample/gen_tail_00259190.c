/* GT PSP EBOOT 0x00259190 - true tail call to 0x00272ab4. */
#include "gen_r4u_sample.h"

u32 gen_tail_00259190(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00259190_00272ab4(value, value2);
}

/* GT PSP EBOOT 0x0024f224 - true tail call to 0x0024eab0. */
#include "gen_r4u_sample.h"

u32 gen_tail_0024f224(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0024f224_0024eab0(value, value2);
}

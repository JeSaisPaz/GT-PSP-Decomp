/* GT PSP EBOOT 0x0025dbc0 - true tail call to 0x00272ab4. */
#include "gen_r4u_sample.h"

u32 gen_tail_0025dbc0(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0025dbc0_00272ab4(value, value2);
}

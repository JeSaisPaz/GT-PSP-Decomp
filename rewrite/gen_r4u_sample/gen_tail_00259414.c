/* GT PSP EBOOT 0x00259414 - true tail call to 0x00257ab8. */
#include "gen_r4u_sample.h"

u32 gen_tail_00259414(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00259414_00257ab8(value, value2);
}

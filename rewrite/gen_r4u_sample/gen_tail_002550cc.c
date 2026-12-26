/* GT PSP EBOOT 0x002550cc - true tail call to 0x00257a78. */
#include "gen_r4u_sample.h"

u32 gen_tail_002550cc(void *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_002550cc_00257a78(value, value2);
}

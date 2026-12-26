/* GT PSP EBOOT 0x002492f0 - true tail call to 0x0024c8e0. */
#include "gen_r4u_sample.h"

void gen_tail_002492f0(GenTailObj_002492f0 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_002492f0_0024c8e0(value->f_78, value2);
    return;
}

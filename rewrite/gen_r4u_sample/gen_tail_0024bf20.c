/* GT PSP EBOOT 0x0024bf20 - true tail call to 0x00331254. */
#include "gen_r4u_sample.h"

void gen_tail_0024bf20(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_0024bf20_00331254(value2);
    return;
}

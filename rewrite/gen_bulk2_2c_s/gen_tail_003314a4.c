/* GT PSP EBOOT 0x003314a4 - true tail call to 0x00331254. */
#include "gen_bulk2_2c_s.h"

void gen_tail_003314a4(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_003314a4_00331254((u32)(value2));
    return;
}

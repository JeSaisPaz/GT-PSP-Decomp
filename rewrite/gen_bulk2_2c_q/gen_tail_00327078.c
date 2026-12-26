/* GT PSP EBOOT 0x00327078 - true tail call to 0x00331254. */
#include "gen_bulk2_2c_q.h"

void gen_tail_00327078(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00327078_00331254((u32)(value2));
    return;
}

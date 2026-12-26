/* GT PSP EBOOT 0x003182b4 - true tail call to 0x00318264. */
#include "gen_r6_sample.h"

void gen_tail_003182b4(u32 value)
{
    (void)value;
    gen_tailcallee_003182b4_00318264(value, 4294967295u);
    return;
}

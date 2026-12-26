/* GT PSP EBOOT 0x001c04a8 - true tail call to 0x001737e0. */
#include "b07_proj_r2_00.h"

/* j 0x1737e0 passes $f12 and a0 through unchanged (EABI: float and int args use separate registers) */
void gen_tail_001c04a8(float value_float, u32 value2)
{
    gen_tailcallee_001c04a8_001737e0(value_float, value2);
    return;
}

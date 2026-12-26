/* GT PSP EBOOT 0x001c08ac - true tail call to 0x001c0810. */
#include "b07_proj_r2_00.h"

void gen_tail_001c08ac(u32 value, u32 value2)
{
    /* delay slot of the tail jump: sw a1,0x184(a0) */
    ((u32 *) gt_ptr_from_u32(value))[0x184 / 4] = value2;
    gen_tailcallee_001c08ac_001c0810(value, value2);
    return;
}

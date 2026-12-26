/* GT PSP EBOOT 0x00065244 - true tail call to 0x00065e60. */
#include "gen_front_06.h"

void gen_tail_00065244(GenTailObj_00065244 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00065244_00065e60(((void *)value + 432), gt_ptr_from_u32(value2));
    return;
}

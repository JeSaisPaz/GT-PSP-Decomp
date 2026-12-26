/* GT PSP EBOOT 0x00220b04 - true tail call to 0x00220ae4. */
#include "gen_save_22.h"

void gen_tail_00220b04(GenTailObj_00220b04 *value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00220b04_00220ae4(value->f_14, gt_ptr_from_u32(value2));
    return;
}

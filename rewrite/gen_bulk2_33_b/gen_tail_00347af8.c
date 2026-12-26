/* GT PSP EBOOT 0x00347af8 - true tail call to 0x00347ab0. */
#include "gen_bulk2_33_b.h"

void gen_tail_00347af8(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    gen_tailcallee_00347af8_00347ab0((u32)(value), gt_ptr_from_u32(value2), gt_ptr_from_u32(value2));
    return;
}

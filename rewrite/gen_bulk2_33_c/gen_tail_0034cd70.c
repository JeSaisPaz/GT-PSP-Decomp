/* GT PSP EBOOT 0x0034cd70 - true tail call to 0x0034cc8c. */
#include "gen_bulk2_33_c.h"
#include "../include/gt_fpu.h"

u32 gen_tail_0034cd70(u32 value)
{
    (void)value;
    return gt_fpu_bits(gen_tailcallee_0034cd70_0034cc8c((u32)(value), gt_ptr_from_u32(value)));
}

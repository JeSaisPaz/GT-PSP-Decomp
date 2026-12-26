/* GT PSP EBOOT 0x000aeb44 - true tail call to 0x000aea04. */
#include "g2m_b02.h"

u32 gen_tail_000aeb44(GenTailObj_000aeb44 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return gen_tailcallee_000aeb44_000aea04(value->f_4, value2, gt_ptr_from_u32(value3));
}

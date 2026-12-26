/* GT PSP EBOOT 0x00125464 - true tail call to 0x00124794. */
#include "b04_course_03.h"

u32 gen_tail_00125464(GenTailObj_00125464 *value)
{
    (void)value;
    return gt_fpu_bits(gen_tailcallee_00125464_00124794(value->f_8));
}

/* GT PSP EBOOT 0x00125408 - true tail call to 0x00124d44. */
#include "b04_course_03.h"

float gen_tail_00125408(GenTailObj_00125408 *value)
{
    return gen_tailcallee_00125408_00124d44(gt_ptr_from_u32(value->f_8));
}

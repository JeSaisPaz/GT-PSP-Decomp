/* GT PSP EBOOT 0x00125438 - true tail call to 0x00124124. */
#include "b04_course_03.h"

u32 gen_tail_00125438(GenTailObj_00125438 *value)
{
    return gt_fpu_bits(gen_tailcallee_00125438_00124124(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 8)))));
}

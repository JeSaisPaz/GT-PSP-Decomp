/* GT PSP EBOOT 0x00125430 - true tail call to 0x001240f4. */
#include "b04_course_03.h"

u32 gen_tail_00125430(GenTailObj_00125430 *value)
{
    return gt_fpu_bits(gen_tailcallee_00125430_001240f4(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 8)))));
}

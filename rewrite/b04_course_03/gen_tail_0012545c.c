/* GT PSP EBOOT 0x0012545c - true tail call to 0x00124174. */
#include "b04_course_03.h"

u32 gen_tail_0012545c(GenTailObj_0012545c *value)
{
    return gt_fpu_bits(gen_tailcallee_0012545c_00124174(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 8)))));
}

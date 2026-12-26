/* GT PSP EBOOT 0x0010f524 - true tail call to 0x0010ef40. */
#include "b04_course_r2_00.h"

u32 gen_tail_0010f524(GenTailObj_0010f524 *value)
{
    (void)value;
    return gen_tailcallee_0010f524_0010ef40(value->f_0);
}

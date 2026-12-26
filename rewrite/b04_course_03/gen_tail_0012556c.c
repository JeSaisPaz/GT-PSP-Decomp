/* GT PSP EBOOT 0x0012556c - true tail call to 0x001235a8. */
#include "b04_course_03.h"

u32 gen_tail_0012556c(GenTailObj_0012556c *value)
{
    (void)value;
    return gen_tailcallee_0012556c_001235a8(value->f_8);
}

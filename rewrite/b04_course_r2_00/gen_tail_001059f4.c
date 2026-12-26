/* GT PSP EBOOT 0x001059f4 - true tail call to 0x001059b8. */
#include "b04_course_r2_00.h"

void gen_tail_001059f4(GenTailObj_001059f4 *value, u32 value2)
{
    (void)value;
    (void)value2;
    value->f_0 = (u32) 0u;
    gen_tailcallee_001059f4_001059b8(value, value2);
    return;
}

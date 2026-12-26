/* GT PSP EBOOT 0x0010a75c - true tail call to 0x0010a41c. */
#include "b04_course_r2_00.h"

u32 gen_tail_0010a75c(u32 value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0010a75c_0010a41c(value, value2, 0u);
}

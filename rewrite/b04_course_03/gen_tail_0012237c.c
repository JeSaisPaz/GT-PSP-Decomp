/* GT PSP EBOOT 0x0012237c - true tail call to 0x0012232c. */
#include "b04_course_03.h"

void *gen_tail_0012237c(void *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_0012237c_0012232c(value, value2);
}

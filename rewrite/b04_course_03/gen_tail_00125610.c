/* GT PSP EBOOT 0x00125610 - true tail call to 0x001240d8. */
#include "b04_course_03.h"

u32 gen_tail_00125610(GenTailObj_00125610 *value, void *value2)
{
    (void)value;
    (void)value2;
    return gen_tailcallee_00125610_001240d8(value->f_8, value2);
}

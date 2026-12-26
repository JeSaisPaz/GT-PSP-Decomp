/* GT PSP EBOOT 0x00126924 - true tail call to 0x0031cba0. */
#include "b04_course_03.h"

void gen_tail_00126924(void *value, u32 value2, u32 value3, void *value4)
{
    (void)value;
    (void)value2;
    (void)value3;
    (void)value4;
    gen_tailcallee_00126924_0031cba0(value4);
    return;
}

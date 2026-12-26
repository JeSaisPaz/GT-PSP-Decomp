/* GT PSP EBOOT 0x0010cc0c - stores the f12 argument into EBOOT 0x004d98a0 (amt911 evidence). */
#include "b04_course_r2_00.h"

void gen_fstore_0010cc0c(float value)
{
    gen_fdata_004d98a0 = value;
    return;
}

/* GT PSP EBOOT 0x00448b9c - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern void r8u_call_00360654(void * p0);

void r8u_fn_00448b9c(u32 value, R8uV00448b9c_0 * value2)
{
    s32 tmp;

    (void)value;

    tmp = value2->f_8 + -1;
    value2->f_8 = tmp;
    if (tmp == -1) {
        r8u_call_00360654(value2);
        return;
    }
    return;
}
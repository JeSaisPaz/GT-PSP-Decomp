/* GT PSP EBOOT 0x00448bc4 - translated from EBOOT decompilation */
#include "r8u_t09.h"

void r8u_fn_00448bc4(u32 value, R8uV00448bc4_0 * other, R8uV00448bc4_1 * third)
{
    u32 tmp;

    (void)value;

    tmp = third->f_4;
    other->f_0 = third->f_0;
    other->f_4 = tmp;
    return;
}